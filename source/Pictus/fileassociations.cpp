#include "fileassociations.h"

#ifdef _WIN32

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <shellapi.h>
#include <shlobj.h>

#include <iterator>
#include <string>

namespace App
{
	namespace
	{
		const wchar_t* AppDisplayName = L"Pictus V2";
		const wchar_t* CapabilitiesKey = L"Software\\PictusV2\\Capabilities";
		const wchar_t* CapabilitiesPath = L"Software\\PictusV2\\Capabilities";

		struct Association
		{
			const wchar_t* Extension;
			const wchar_t* ProgId;
			const wchar_t* Description;
		};

		const Association Associations[] = {
			{ L".bmp", L"PictusV2.BMP", L"BMP image" },
			{ L".gif", L"PictusV2.GIF", L"GIF image" },
			{ L".jpg", L"PictusV2.JPG", L"JPEG image" },
			{ L".jpeg", L"PictusV2.JPG", L"JPEG image" },
			{ L".jpe", L"PictusV2.JPG", L"JPEG image" },
			{ L".jfif", L"PictusV2.JPG", L"JPEG image" },
			{ L".png", L"PictusV2.PNG", L"PNG image" },
			{ L".pcx", L"PictusV2.PCX", L"PCX image" },
			{ L".psd", L"PictusV2.PSD", L"Photoshop image" },
			{ L".psp", L"PictusV2.PSP", L"Paint Shop Pro image" },
			{ L".pspimage", L"PictusV2.PSP", L"Paint Shop Pro image" },
			{ L".tga", L"PictusV2.TGA", L"TGA image" },
			{ L".tif", L"PictusV2.TIF", L"TIFF image" },
			{ L".tiff", L"PictusV2.TIF", L"TIFF image" },
			{ L".wbm", L"PictusV2.WBMP", L"WBMP image" },
			{ L".wbmp", L"PictusV2.WBMP", L"WBMP image" },
			{ L".webp", L"PictusV2.WEBP", L"WebP image" },
			{ L".xif", L"PictusV2.TIF", L"TIFF image" },
			{ L".xyz", L"PictusV2.XYZ", L"XYZ image" },
		};

		bool SetStringValue(HKEY root, const wchar_t* subKey, const wchar_t* valueName, const std::wstring& value)
		{
			HKEY key = nullptr;
			if (RegCreateKeyExW(root, subKey, 0, nullptr, 0, KEY_WRITE, nullptr, &key, nullptr) != ERROR_SUCCESS)
			{
				return false;
			}

			const DWORD byteCount = static_cast<DWORD>((value.size() + 1) * sizeof(wchar_t));
			const LONG result = RegSetValueExW(
				key,
				valueName,
				0,
				REG_SZ,
				reinterpret_cast<const BYTE*>(value.c_str()),
				byteCount);
			RegCloseKey(key);
			return result == ERROR_SUCCESS;
		}

		std::wstring GetExecutablePath()
		{
			wchar_t buffer[32768] = {};
			const DWORD length = GetModuleFileNameW(nullptr, buffer, static_cast<DWORD>(std::size(buffer)));
			if (length == 0 || length >= std::size(buffer))
			{
				return {};
			}
			return std::wstring(buffer, length);
		}
	}

	bool RegisterPictusV2AsPhotoApp()
	{
		const std::wstring exePath = GetExecutablePath();
		if (exePath.empty())
		{
			return false;
		}

		bool success = true;
		success &= SetStringValue(HKEY_CURRENT_USER, CapabilitiesKey, L"ApplicationName", AppDisplayName);
		success &= SetStringValue(HKEY_CURRENT_USER, CapabilitiesKey, L"ApplicationDescription", L"Pictus V2 is a fast, lightweight image viewer.");

		const std::wstring iconValue = L"\"" + exePath + L"\",0";
		const std::wstring commandValue = L"\"" + exePath + L"\" \"%1\"";
		success &= SetStringValue(HKEY_CURRENT_USER, CapabilitiesKey, L"ApplicationIcon", iconValue);

		for (const Association& association : Associations)
		{
			success &= SetStringValue(HKEY_CURRENT_USER, L"Software\\PictusV2\\Capabilities\\FileAssociations", association.Extension, association.ProgId);

			const std::wstring progIdKey = std::wstring(L"Software\\Classes\\") + association.ProgId;
			success &= SetStringValue(HKEY_CURRENT_USER, progIdKey.c_str(), nullptr, association.Description);
			success &= SetStringValue(HKEY_CURRENT_USER, (progIdKey + L"\\DefaultIcon").c_str(), nullptr, iconValue);
			success &= SetStringValue(HKEY_CURRENT_USER, (progIdKey + L"\\shell\\open\\command").c_str(), nullptr, commandValue);
		}

		success &= SetStringValue(HKEY_CURRENT_USER, L"Software\\RegisteredApplications", AppDisplayName, CapabilitiesPath);

		SHChangeNotify(SHCNE_ASSOCCHANGED, SHCNF_IDLIST, nullptr, nullptr);
		return success;
	}

	bool UnregisterPictusV2AsPhotoApp()
	{
		bool success = true;

		if (RegDeleteTreeW(HKEY_CURRENT_USER, L"Software\\PictusV2") != ERROR_SUCCESS)
		{
			success = false;
		}

		HKEY registeredApps = nullptr;
		if (RegOpenKeyExW(HKEY_CURRENT_USER, L"Software\\RegisteredApplications", 0, KEY_SET_VALUE, &registeredApps) == ERROR_SUCCESS)
		{
			if (RegDeleteValueW(registeredApps, AppDisplayName) != ERROR_SUCCESS)
			{
				success = false;
			}
			RegCloseKey(registeredApps);
		}
		else
		{
			success = false;
		}

		const wchar_t* deletedProgIds[32] = {};
		size_t deletedCount = 0;
		for (const Association& association : Associations)
		{
			bool seen = false;
			for (size_t i = 0; i < deletedCount; ++i)
			{
				if (wcscmp(deletedProgIds[i], association.ProgId) == 0)
				{
					seen = true;
					break;
				}
			}
			if (seen)
			{
				continue;
			}
			deletedProgIds[deletedCount++] = association.ProgId;
			const std::wstring progIdKey = std::wstring(L"Software\\Classes\\") + association.ProgId;
			if (RegDeleteTreeW(HKEY_CURRENT_USER, progIdKey.c_str()) != ERROR_SUCCESS)
			{
				success = false;
			}
		}

		SHChangeNotify(SHCNE_ASSOCCHANGED, SHCNF_IDLIST, nullptr, nullptr);
		return success;
	}

	bool OpenDefaultAppsSettings()
	{
		const wchar_t* registeredAppUri = L"ms-settings:defaultapps?registeredAppUser=Pictus%20V2";
		HINSTANCE result = ShellExecuteW(nullptr, L"open", registeredAppUri, nullptr, nullptr, SW_SHOWNORMAL);
		if (reinterpret_cast<INT_PTR>(result) <= 32)
		{
			result = ShellExecuteW(nullptr, L"open", L"ms-settings:defaultapps", nullptr, nullptr, SW_SHOWNORMAL);
		}
		return reinterpret_cast<INT_PTR>(result) > 32;
	}
}
#else
namespace App
{
	bool RegisterPictusV2AsPhotoApp() { return false; }
	bool UnregisterPictusV2AsPhotoApp() { return false; }
	bool OpenDefaultAppsSettings() { return false; }
}
#endif
