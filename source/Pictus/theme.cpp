#include "theme.h"

#include <wx/window.h>
#include <wx/settings.h>
#include <wx/toplevel.h>

#include <vector>

#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#endif

namespace Win {
	namespace {
		bool g_darkMode = true;

#ifdef _WIN32
		typedef int (WINAPI *SetPreferredAppModeFn)(int);
		typedef BOOL (WINAPI *AllowDarkModeForWindowFn)(HWND, BOOL);
		typedef void (WINAPI *FlushMenuThemesFn)();
		typedef HRESULT (WINAPI *DwmSetWindowAttributeFn)(HWND, DWORD, LPCVOID, DWORD);
		typedef HRESULT (WINAPI *SetWindowThemeFn)(HWND, LPCWSTR, LPCWSTR);

		struct ThemeApi {
			SetPreferredAppModeFn SetPreferredAppMode = nullptr;
			AllowDarkModeForWindowFn AllowDarkModeForWindow = nullptr;
			FlushMenuThemesFn FlushMenuThemes = nullptr;
			DwmSetWindowAttributeFn DwmSetWindowAttribute = nullptr;
			SetWindowThemeFn SetWindowTheme = nullptr;
		};

		ThemeApi& Api() {
			static ThemeApi api;
			static bool loaded = false;
			if (!loaded) {
				loaded = true;
				HMODULE uxtheme = LoadLibraryW(L"uxtheme.dll");
				if (uxtheme != nullptr) {
					api.SetPreferredAppMode = reinterpret_cast<SetPreferredAppModeFn>(GetProcAddress(uxtheme, MAKEINTRESOURCEA(135)));
					api.AllowDarkModeForWindow = reinterpret_cast<AllowDarkModeForWindowFn>(GetProcAddress(uxtheme, MAKEINTRESOURCEA(133)));
					api.FlushMenuThemes = reinterpret_cast<FlushMenuThemesFn>(GetProcAddress(uxtheme, MAKEINTRESOURCEA(136)));
					api.SetWindowTheme = reinterpret_cast<SetWindowThemeFn>(GetProcAddress(uxtheme, "SetWindowTheme"));
				}
				HMODULE dwmapi = LoadLibraryW(L"dwmapi.dll");
				if (dwmapi != nullptr) {
					api.DwmSetWindowAttribute = reinterpret_cast<DwmSetWindowAttributeFn>(GetProcAddress(dwmapi, "DwmSetWindowAttribute"));
				}
			}
			return api;
		}

		void ApplyNativeTheme(wxWindow* window, bool dark) {
			if (window == nullptr) {
				return;
			}
			HWND hwnd = window->GetHandle();
			if (hwnd == nullptr) {
				return;
			}
			auto& api = Api();
			if (api.AllowDarkModeForWindow != nullptr) {
				api.AllowDarkModeForWindow(hwnd, dark ? TRUE : FALSE);
			}
			if (api.SetWindowTheme != nullptr) {
				api.SetWindowTheme(hwnd, dark ? L"DarkMode_Explorer" : L"Explorer", nullptr);
			}
			if (window->IsTopLevel() && api.DwmSetWindowAttribute != nullptr) {
				BOOL useDark = dark ? TRUE : FALSE;
				// 20 is DWMWA_USE_IMMERSIVE_DARK_MODE on Windows 10 2004+; 19 on older builds.
				if (FAILED(api.DwmSetWindowAttribute(hwnd, 20, &useDark, sizeof(useDark)))) {
					api.DwmSetWindowAttribute(hwnd, 19, &useDark, sizeof(useDark));
				}
			}
		}
#else
		void ApplyNativeTheme(wxWindow*, bool) {}
#endif

		void ApplyThemeRecursive(wxWindow* window, bool dark) {
			if (window == nullptr) {
				return;
			}

			ApplyNativeTheme(window, dark);

			if (window->GetName() != "ThemeSkip") {
				if (dark) {
					const wxColour background(32, 32, 32);
					const wxColour foreground(235, 235, 235);
					window->SetBackgroundColour(background);
					window->SetForegroundColour(foreground);
				}
				else {
					window->SetBackgroundColour(wxSystemSettings::GetColour(wxSYS_COLOUR_WINDOW));
					window->SetForegroundColour(wxSystemSettings::GetColour(wxSYS_COLOUR_WINDOWTEXT));
				}
			}

			for (wxWindow* child : window->GetChildren()) {
				ApplyThemeRecursive(child, dark);
			}

			window->Refresh();
			window->Update();
		}
	}

	void ApplyAppTheme(bool dark) {
		g_darkMode = dark;
#ifdef _WIN32
		auto& api = Api();
		if (api.SetPreferredAppMode != nullptr) {
			// 2 = ForceDark, 3 = ForceLight.
			api.SetPreferredAppMode(dark ? 2 : 3);
		}
		if (api.FlushMenuThemes != nullptr) {
			api.FlushMenuThemes();
		}
#endif

		std::vector<wxWindow*> topLevels;
		for (wxWindow* window : wxTopLevelWindows) {
			topLevels.push_back(window);
		}
		for (wxWindow* window : topLevels) {
			ApplyThemeRecursive(window, dark);
		}
	}

	bool IsDarkMode() {
		return g_darkMode;
	}

	void ApplyTheme(wxWindow* window) {
		ApplyThemeRecursive(window, g_darkMode);
	}

	void TrimWorkingSet() {
#ifdef _WIN32
		SetProcessWorkingSetSize(GetCurrentProcess(), static_cast<SIZE_T>(-1), static_cast<SIZE_T>(-1));
#endif
	}
}
