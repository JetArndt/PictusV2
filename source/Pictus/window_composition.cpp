#include "window_composition.h"

#include <wx/window.h>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

namespace Win {
	namespace {
		const COLORREF ChromaKeyColor = RGB(255, 0, 255);

		void RemoveLayeredStyle(HWND hwnd) {
			LONG_PTR exStyle = GetWindowLongPtrW(hwnd, GWL_EXSTYLE);
			SetWindowLongPtrW(hwnd, GWL_EXSTYLE, exStyle & ~static_cast<LONG_PTR>(WS_EX_LAYERED));
		}
	}

	WindowComposition::WindowComposition() {
	}

	WindowComposition::~WindowComposition() {
		if (m_window != nullptr) {
			RemoveLayeredStyle(static_cast<HWND>(m_window));
		}
	}

	void WindowComposition::Apply(wxWindow* window, const Reg::RenderSettings& settings) {
		m_window = window != nullptr ? window->GetHandle() : nullptr;
		m_mode = settings.Mode;

		if (m_window == nullptr) {
			return;
		}

		auto hwnd = static_cast<HWND>(m_window);
		if (m_mode == Reg::BackgroundMode::Solid) {
			RemoveLayeredStyle(hwnd);
			return;
		}

		LONG_PTR exStyle = GetWindowLongPtrW(hwnd, GWL_EXSTYLE);
		SetWindowLongPtrW(hwnd, GWL_EXSTYLE, exStyle | WS_EX_LAYERED);
		SetLayeredWindowAttributes(hwnd, ChromaKeyColor, 255, LWA_COLORKEY | LWA_ALPHA);
	}
}
