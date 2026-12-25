#include "ipc_server.h"
#include "viewer.h"

#include <string>

#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

namespace IPC
{
	struct OpenFileServer::Impl
	{
		App::Viewer* viewer = nullptr;
		HWND window = nullptr;
		std::wstring className;

		static LRESULT CALLBACK WindowProc(HWND hwnd, UINT message, WPARAM wParam, LPARAM lParam)
		{
			if (message == WM_NCCREATE)
			{
				auto* create = reinterpret_cast<CREATESTRUCTW*>(lParam);
				auto* self = static_cast<Impl*>(create->lpCreateParams);
				SetWindowLongPtrW(hwnd, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(self));
				self->window = hwnd;
				return TRUE;
			}

			auto* self = reinterpret_cast<Impl*>(GetWindowLongPtrW(hwnd, GWLP_USERDATA));
			if (self != nullptr && message == WM_COPYDATA)
			{
				const auto* copyData = reinterpret_cast<const COPYDATASTRUCT*>(lParam);
				constexpr DWORD MaxOpenFilePayload = 32768;
				if (copyData != nullptr && copyData->lpData != nullptr && copyData->cbData > 0 && copyData->cbData <= MaxOpenFilePayload && self->viewer != nullptr)
				{
					const auto* data = static_cast<const char*>(copyData->lpData);
					self->viewer->SetImageLocation(std::string(data, data + copyData->cbData));
				}
				return TRUE;
			}

			return DefWindowProcW(hwnd, message, wParam, lParam);
		}
	};

	OpenFileServer::OpenFileServer(App::Viewer* viewer) :
		m_impl(std::make_unique<Impl>())
	{
		m_impl->viewer = viewer;
	}

	OpenFileServer::~OpenFileServer()
	{
		if (m_impl && m_impl->window != nullptr)
		{
			DestroyWindow(m_impl->window);
			m_impl->window = nullptr;
		}
		if (m_impl && !m_impl->className.empty())
		{
			UnregisterClassW(m_impl->className.c_str(), GetModuleHandleW(nullptr));
		}
	}

	bool OpenFileServer::Create(const wchar_t* className)
	{
		m_impl->className = className;

		WNDCLASSEXW windowClass = {};
		windowClass.cbSize = sizeof(windowClass);
		windowClass.lpfnWndProc = &Impl::WindowProc;
		windowClass.hInstance = GetModuleHandleW(nullptr);
		windowClass.lpszClassName = m_impl->className.c_str();
		if (RegisterClassExW(&windowClass) == 0 && GetLastError() != ERROR_CLASS_ALREADY_EXISTS)
		{
			return false;
		}

		m_impl->window = CreateWindowExW(
			0,
			m_impl->className.c_str(),
			L"Pictus V2 IPC",
			WS_OVERLAPPED,
			0, 0, 0, 0,
			nullptr,
			nullptr,
			windowClass.hInstance,
			m_impl.get());

		return m_impl->window != nullptr;
	}
}
#else
namespace IPC
{
	struct OpenFileServer::Impl
	{
		App::Viewer* viewer = nullptr;
	};

	OpenFileServer::OpenFileServer(App::Viewer* viewer) :
		m_impl(std::make_unique<Impl>())
	{
		m_impl->viewer = viewer;
	}

	OpenFileServer::~OpenFileServer() = default;

	bool OpenFileServer::Create(const wchar_t*)
	{
		// TODO: listen on a Unix domain socket for forwarded opens.
		return true;
	}
}
#endif
