#include "../sysinfo.h"
#include "../types.h"
#include "../exception.h"
#include <linux/limits.h>
#include <unistd.h>
#include <cstdlib>

namespace Sys {
	namespace Info {
		uint64_t TotalPhysicalMemory()
		{
			long pages = sysconf(_SC_PHYS_PAGES);
			long pageSize = sysconf(_SC_PAGE_SIZE);
			if (pages > 0 && pageSize > 0) {
				return static_cast<uint64_t>(pages) * static_cast<uint64_t>(pageSize);
			}
			return static_cast<uint64_t>(8) * 1024 * 1024 * 1024;
		}

		Intl::Language SystemLanguage()
		{
			const char* lang = std::getenv("LANG");
			if (lang != nullptr) {
				std::string value(lang);
				if (value.rfind("sv", 0) == 0) return Intl::Language::Swedish;
			}
			return Intl::Language::English;
		}

		const std::string ExePath()
		{
			// For fuck sake, another os with a hard-coded path length limit?
			char dest[PATH_MAX] = {0};
			auto written = readlink("/proc/self/exe", dest, PATH_MAX);
			if (written == -1)
			{
				throw EXCEPTION(std::runtime_error, "readlink on /proc/self/exec failed");
			}
			return std::string(dest, written);
		}

		std::string InvalidFilenameCharacters()
		{
			return "/";
		}
	}
}
