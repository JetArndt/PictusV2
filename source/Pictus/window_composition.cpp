#include "window_composition.h"

#include <wx/window.h>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <windowsx.h>

#include <algorithm>
#include <vector>

namespace Win {
	namespace {
		const COLORREF ChromaKeyColor = RGB(255, 0, 255);
		const BYTE GlassTintAlpha = 140;
		const int BlurDownscale = 12;
		const int BlurRadius = 3;
		const int BlurPasses = 2;

		struct BackdropState {
			COLORREF color = RGB(255, 255, 255);
			int smallWidth = 0;
			int smallHeight = 0;
			std::vector<uint32_t> pixels;
			HDC memoryDc = nullptr;
			HBITMAP bitmap = nullptr;
			void* bits = nullptr;
		};

		const wchar_t* BackdropClassName = L"PictusV2GlassBackdrop";

		void BlendTint(std::vector<uint32_t>& pixels, COLORREF tint) {
			const uint32_t tintR = GetRValue(tint);
			const uint32_t tintG = GetGValue(tint);
			const uint32_t tintB = GetBValue(tint);
			const uint32_t alpha = GlassTintAlpha;
			const uint32_t invAlpha = 255 - alpha;

			for (uint32_t& pixel : pixels) {
				const uint32_t blue = pixel & 0xff;
				const uint32_t green = (pixel >> 8) & 0xff;
				const uint32_t red = (pixel >> 16) & 0xff;

				const uint32_t outR = (tintR * alpha + red * invAlpha) / 255;
				const uint32_t outG = (tintG * alpha + green * invAlpha) / 255;
				const uint32_t outB = (tintB * alpha + blue * invAlpha) / 255;
				pixel = 0xff000000u | (outR << 16) | (outG << 8) | outB;
			}
		}

		void FillTint(std::vector<uint32_t>& pixels, COLORREF tint) {
			const uint32_t color = 0xff000000u | (GetRValue(tint) << 16) | (GetGValue(tint) << 8) | GetBValue(tint);
			std::fill(pixels.begin(), pixels.end(), color);
		}

		void BlurHorizontal(const std::vector<uint32_t>& source, std::vector<uint32_t>& dest, int width, int height, int radius) {
			const int window = radius * 2 + 1;
			for (int y = 0; y < height; ++y) {
				for (int x = 0; x < width; ++x) {
					uint32_t red = 0, green = 0, blue = 0;
					for (int offset = -radius; offset <= radius; ++offset) {
						const int sampleX = std::max(0, std::min(width - 1, x + offset));
						const uint32_t pixel = source[static_cast<size_t>(y) * width + sampleX];
						red += (pixel >> 16) & 0xff;
						green += (pixel >> 8) & 0xff;
						blue += pixel & 0xff;
					}
					dest[static_cast<size_t>(y) * width + x] = 0xff000000u | ((red / window) << 16) | ((green / window) << 8) | (blue / window);
				}
			}
		}

		void BlurVertical(const std::vector<uint32_t>& source, std::vector<uint32_t>& dest, int width, int height, int radius) {
			const int window = radius * 2 + 1;
			for (int y = 0; y < height; ++y) {
				for (int x = 0; x < width; ++x) {
					uint32_t red = 0, green = 0, blue = 0;
					for (int offset = -radius; offset <= radius; ++offset) {
						const int sampleY = std::max(0, std::min(height - 1, y + offset));
						const uint32_t pixel = source[static_cast<size_t>(sampleY) * width + x];
						red += (pixel >> 16) & 0xff;
						green += (pixel >> 8) & 0xff;
						blue += pixel & 0xff;
					}
					dest[static_cast<size_t>(y) * width + x] = 0xff000000u | ((red / window) << 16) | ((green / window) << 8) | (blue / window);
				}
			}
		}

		void BlurPixels(std::vector<uint32_t>& pixels, int width, int height) {
			std::vector<uint32_t> temp(pixels.size());
			for (int pass = 0; pass < BlurPasses; ++pass) {
				BlurHorizontal(pixels, temp, width, height, BlurRadius);
				BlurVertical(temp, pixels, width, height, BlurRadius);
			}
		}

		void DestroyBackdropBitmap(BackdropState& state) {
			if (state.memoryDc != nullptr) {
				DeleteDC(state.memoryDc);
				state.memoryDc = nullptr;
			}
			if (state.bitmap != nullptr) {
				DeleteObject(state.bitmap);
				state.bitmap = nullptr;
			}
			state.bits = nullptr;
		}

		void UpdateBackdropBitmap(BackdropState& state) {
			DestroyBackdropBitmap(state);
			if (state.smallWidth <= 0 || state.smallHeight <= 0 || state.pixels.empty()) {
				return;
			}
			HDC screenDc = GetDC(nullptr);
			state.memoryDc = CreateCompatibleDC(screenDc);
			BITMAPINFO bitmapInfo = {};
			bitmapInfo.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
			bitmapInfo.bmiHeader.biWidth = state.smallWidth;
			bitmapInfo.bmiHeader.biHeight = -state.smallHeight;
			bitmapInfo.bmiHeader.biPlanes = 1;
			bitmapInfo.bmiHeader.biBitCount = 32;
			bitmapInfo.bmiHeader.biCompression = BI_RGB;
			state.bitmap = CreateDIBSection(screenDc, &bitmapInfo, DIB_RGB_COLORS, &state.bits, nullptr, 0);
			ReleaseDC(nullptr, screenDc);
			if (state.bitmap != nullptr && state.bits != nullptr && state.memoryDc != nullptr) {
				std::copy(state.pixels.begin(), state.pixels.end(), static_cast<uint32_t*>(state.bits));
				SelectObject(state.memoryDc, state.bitmap);
			}
		}

		void FlushDwm() {
			typedef HRESULT(WINAPI* DwmFlushFn)();
			HMODULE dwmapi = LoadLibraryW(L"dwmapi.dll");
			if (dwmapi != nullptr) {
				auto flush = reinterpret_cast<DwmFlushFn>(GetProcAddress(dwmapi, "DwmFlush"));
				if (flush != nullptr) {
					flush();
				}
			}
		}

		void CaptureBlurredBackground(BackdropState& state, HWND mainWindow, HWND backdrop) {
			RECT rect;
			if (!GetWindowRect(mainWindow, &rect)) {
				return;
			}
			const int width = rect.right - rect.left;
			const int height = rect.bottom - rect.top;
			if (width <= 0 || height <= 0) {
				return;
			}

			state.smallWidth = std::max(1, (width + BlurDownscale - 1) / BlurDownscale);
			state.smallHeight = std::max(1, (height + BlurDownscale - 1) / BlurDownscale);
			state.pixels.assign(static_cast<size_t>(state.smallWidth) * static_cast<size_t>(state.smallHeight), 0);

			// Make our own windows invisible for one capture frame so the screen contains only what is behind us.
			SetLayeredWindowAttributes(mainWindow, ChromaKeyColor, 0, LWA_COLORKEY | LWA_ALPHA);
			ShowWindow(backdrop, SW_HIDE);
			FlushDwm();

			HDC screenDc = GetDC(nullptr);
			HDC memoryDc = CreateCompatibleDC(screenDc);
			BITMAPINFO bitmapInfo = {};
			bitmapInfo.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
			bitmapInfo.bmiHeader.biWidth = state.smallWidth;
			bitmapInfo.bmiHeader.biHeight = -state.smallHeight;
			bitmapInfo.bmiHeader.biPlanes = 1;
			bitmapInfo.bmiHeader.biBitCount = 32;
			bitmapInfo.bmiHeader.biCompression = BI_RGB;

			void* dibBits = nullptr;
			HBITMAP dib = CreateDIBSection(screenDc, &bitmapInfo, DIB_RGB_COLORS, &dibBits, nullptr, 0);
			if (dib != nullptr && dibBits != nullptr) {
				HGDIOBJ previous = SelectObject(memoryDc, dib);
				SetStretchBltMode(memoryDc, HALFTONE);
				SetBrushOrgEx(memoryDc, 0, 0, nullptr);
				BOOL copied = StretchBlt(
					memoryDc, 0, 0, state.smallWidth, state.smallHeight,
					screenDc, rect.left, rect.top, width, height,
					SRCCOPY | CAPTUREBLT);
				if (copied) {
					const auto* source = static_cast<const uint32_t*>(dibBits);
					std::copy(source, source + state.pixels.size(), state.pixels.begin());
				}
				SelectObject(memoryDc, previous);
				DeleteObject(dib);
			}

			DeleteDC(memoryDc);
			ReleaseDC(nullptr, screenDc);

			SetLayeredWindowAttributes(mainWindow, ChromaKeyColor, 255, LWA_COLORKEY | LWA_ALPHA);
			FlushDwm();

			if (state.pixels.empty() || std::all_of(state.pixels.begin(), state.pixels.end(), [](uint32_t pixel) { return pixel == 0; })) {
				FillTint(state.pixels, state.color);
			}
			else {
				BlurPixels(state.pixels, state.smallWidth, state.smallHeight);
				BlendTint(state.pixels, state.color);
			}
			UpdateBackdropBitmap(state);
		}

		LRESULT CALLBACK BackdropWindowProc(HWND hwnd, UINT message, WPARAM wParam, LPARAM lParam) {
			auto* state = reinterpret_cast<BackdropState*>(GetWindowLongPtrW(hwnd, GWLP_USERDATA));
			switch (message) {
			case WM_NCCREATE: {
				auto* create = reinterpret_cast<CREATESTRUCTW*>(lParam);
				state = static_cast<BackdropState*>(create->lpCreateParams);
				SetWindowLongPtrW(hwnd, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(state));
				return TRUE;
			}
			case WM_ERASEBKGND:
				return 1;
			case WM_PAINT: {
				PAINTSTRUCT paint;
				HDC dc = BeginPaint(hwnd, &paint);
				if (state != nullptr && dc != nullptr) {
					RECT rect;
					GetClientRect(hwnd, &rect);
					if (state->memoryDc != nullptr && state->bitmap != nullptr && state->smallWidth > 0 && state->smallHeight > 0) {
						SetStretchBltMode(dc, HALFTONE);
						SetBrushOrgEx(dc, 0, 0, nullptr);
						StretchBlt(
							dc,
							0, 0, rect.right - rect.left, rect.bottom - rect.top,
							state->memoryDc,
							0, 0, state->smallWidth, state->smallHeight,
							SRCCOPY);
					}
					else {
						HBRUSH brush = CreateSolidBrush(state->color);
						FillRect(dc, &rect, brush);
						DeleteObject(brush);
					}
				}
				EndPaint(hwnd, &paint);
				return 0;
			}
			case WM_NCHITTEST:
				return HTTRANSPARENT;
			case WM_NCDESTROY:
				SetWindowLongPtrW(hwnd, GWLP_USERDATA, 0);
				if (state != nullptr) {
					DestroyBackdropBitmap(*state);
				}
				delete state;
				return 0;
			default:
				return DefWindowProcW(hwnd, message, wParam, lParam);
			}
		}

		void RegisterBackdropClass() {
			static bool registered = false;
			if (registered) {
				return;
			}

			WNDCLASSEXW windowClass = {};
			windowClass.cbSize = sizeof(windowClass);
			windowClass.lpfnWndProc = &BackdropWindowProc;
			windowClass.hInstance = GetModuleHandleW(nullptr);
			windowClass.lpszClassName = BackdropClassName;
			RegisterClassExW(&windowClass);
			registered = true;
		}
	}

	WindowComposition::WindowComposition() {
	}

	WindowComposition::~WindowComposition() {
		DestroyBackdrop();
		if (m_window != nullptr) {
			auto hwnd = static_cast<HWND>(m_window);
			LONG_PTR exStyle = GetWindowLongPtrW(hwnd, GWL_EXSTYLE);
			SetWindowLongPtrW(hwnd, GWL_EXSTYLE, exStyle & ~static_cast<LONG_PTR>(WS_EX_LAYERED));
		}
	}

	void WindowComposition::Apply(wxWindow* window, const Reg::RenderSettings& settings) {
		m_window = window != nullptr ? window->GetHandle() : nullptr;
		m_mode = settings.Mode;
		m_tint = settings.BackgroundTintColor();

		if (m_window == nullptr) {
			return;
		}

		auto hwnd = static_cast<HWND>(m_window);
		LONG_PTR exStyle = GetWindowLongPtrW(hwnd, GWL_EXSTYLE);
		if (m_mode == Reg::BackgroundMode::Solid) {
			SetWindowLongPtrW(hwnd, GWL_EXSTYLE, exStyle & ~static_cast<LONG_PTR>(WS_EX_LAYERED));
			DestroyBackdrop();
			return;
		}

		SetWindowLongPtrW(hwnd, GWL_EXSTYLE, exStyle | WS_EX_LAYERED);
		SetLayeredWindowAttributes(hwnd, ChromaKeyColor, 255, LWA_COLORKEY | LWA_ALPHA);

		if (m_mode == Reg::BackgroundMode::Glass) {
			EnsureBackdrop();
			UpdateBackdrop();
		}
		else {
			DestroyBackdrop();
		}
	}

	void WindowComposition::SetVisible(bool visible) {
		m_visible = visible;
		UpdateBackdrop();
	}

	void WindowComposition::UpdateBounds() {
		if (m_backdrop == nullptr || m_window == nullptr) {
			return;
		}
		UpdateBackdrop();
	}

	void WindowComposition::DestroyBackdrop() {
		if (m_backdrop != nullptr) {
			DestroyWindow(static_cast<HWND>(m_backdrop));
			m_backdrop = nullptr;
		}
	}

	void WindowComposition::EnsureBackdrop() {
		if (m_backdrop != nullptr || m_window == nullptr) {
			return;
		}

		RegisterBackdropClass();
		auto state = new BackdropState();
		state->color = RGB(m_tint.R, m_tint.G, m_tint.B);
		m_backdrop = CreateWindowExW(
			WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE,
			BackdropClassName,
			L"",
			WS_POPUP,
			0, 0, 0, 0,
			nullptr,
			nullptr,
			GetModuleHandleW(nullptr),
			state);
		if (m_backdrop == nullptr) {
			delete state;
			return;
		}

		CaptureBlurredBackground(*state, static_cast<HWND>(m_window), static_cast<HWND>(m_backdrop));
	}

	void WindowComposition::UpdateBackdrop() {
		if (m_backdrop == nullptr || m_window == nullptr) {
			return;
		}

		auto backdrop = static_cast<HWND>(m_backdrop);
		auto window = static_cast<HWND>(m_window);
		auto* state = reinterpret_cast<BackdropState*>(GetWindowLongPtrW(backdrop, GWLP_USERDATA));

		RECT rect;
		GetWindowRect(window, &rect);
		BOOL show = m_visible && m_mode == Reg::BackgroundMode::Glass;
		SetWindowPos(
			backdrop,
			window,
			rect.left,
			rect.top,
			rect.right - rect.left,
			rect.bottom - rect.top,
			SWP_NOACTIVATE | (show ? SWP_SHOWWINDOW : SWP_HIDEWINDOW));

		if (state != nullptr && show) {
			const COLORREF newColor = RGB(m_tint.R, m_tint.G, m_tint.B);
			const int width = rect.right - rect.left;
			const int height = rect.bottom - rect.top;
			const bool movedOrResized = rect.left != m_lastX || rect.top != m_lastY || width != m_lastWidth || height != m_lastHeight;
			if (state->color != newColor || state->pixels.empty() || movedOrResized) {
				state->color = newColor;
				CaptureBlurredBackground(*state, window, backdrop);
				m_lastX = rect.left;
				m_lastY = rect.top;
				m_lastWidth = width;
				m_lastHeight = height;
			}
			if (show) {
				ShowWindow(backdrop, SW_SHOWNOACTIVATE);
			}
			InvalidateRect(backdrop, nullptr, FALSE);
		}
	}
}
