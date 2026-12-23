#include "fileops.h"
#include "file_reader.h"

#include <filesystem>

namespace IO {
	bool DoFileExist(const std::string& file) {
		if (file.empty()) {
			return false;
		}

		IO::FileReader r(file);
		return r.Open();
	}

	bool DoPathExist(const std::string& file) {
		std::error_code error;
		return std::filesystem::is_directory(std::filesystem::u8path(file), error);
	}

	std::string GetFile(const std::string& s) {
		return std::filesystem::u8path(s).filename().u8string();
	}

	std::string GetTitle(const std::string& s) {
		return std::filesystem::u8path(s).stem().u8string();
	}

	std::string GetExtension(const std::string& s) {
		auto ext = std::filesystem::u8path(s).extension().u8string();
		if (ext.length() > 0 && ext[0] == '.') {
			return ext.substr(1);
		}
		return ext;
	}
}
