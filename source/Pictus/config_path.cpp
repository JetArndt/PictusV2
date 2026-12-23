#include "config_path.h"
#include "orz/exception.h"
#include "orz/fileops.h"
#include "orz/types.h"

#include <wx/stdpaths.h>
#include <filesystem>

std::string ConfigPath(std::string filename) {
	// See if there is an ini next to the .exe-file. If so, use that one (Portable mode).
	wxStandardPaths::Get().UseAppInfo(wxStandardPaths::AppInfo_AppName | wxStandardPaths::AppInfo_VendorName);
	auto currentExe = std::string(wxStandardPaths::Get().GetExecutablePath().ToUTF8());
	auto exePath = std::filesystem::u8path(currentExe).parent_path();
	auto totalExe = (exePath / std::filesystem::u8path(filename)).u8string();
	if(IO::DoFileExist(totalExe))
	{
		return totalExe;
	}

	// Always use the Application Data folder as a base
	auto configDir = std::string(wxStandardPaths::Get().GetUserDataDir().ToUTF8());
	if(configDir.size() == 0)
	{
		DO_THROW(Err::CriticalError, "Could not find settings directory.");
	}

	auto configPath = std::filesystem::u8path(configDir);
	std::error_code error;
	std::filesystem::create_directories(configPath, error);
	auto totalConfig = configPath / std::filesystem::u8path(filename);

	return totalConfig.u8string();
}
