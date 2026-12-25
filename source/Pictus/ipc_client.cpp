#include "ipc_client.h"

#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

namespace IPC
{
	bool SendOpenFile(const wchar_t* className, const std::string& path)
	{
		HWND server = FindWindowW(className, nullptr);
		if (server == nullptr) {
			return false;
		}

		std::string payload = path.empty() ? " " : path;
		COPYDATASTRUCT copyData = {};
		copyData.cbData = static_cast<DWORD>(payload.size());
		copyData.lpData = &payload[0];

		DWORD_PTR result = 0;
		return SendMessageTimeoutW(
			server,
			WM_COPYDATA,
			0,
			reinterpret_cast<LPARAM>(&copyData),
			SMTO_ABORTIFHUNG,
			2000,
			&result) != 0;
	}
}
#else
namespace IPC
{
	bool SendOpenFile(const wchar_t*, const std::string&)
	{
		// TODO: forward to the running instance via a Unix domain socket.
		return false;
	}
}
#endif
