#include "imagecache_fileentry.h"
#include "orz/types.h"

#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#else
#include <chrono>
#include <filesystem>
#endif

namespace Img {
	namespace Internal {
#ifdef _WIN32
		std::time_t FileTimeToUnixTime(const FILETIME& ft)
		{
			if (ft.dwLowDateTime == 0 && ft.dwHighDateTime == 0) {
				return 0;
			}
			const uint64_t ticks = (static_cast<uint64_t>(ft.dwHighDateTime) << 32) | ft.dwLowDateTime;
			const uint64_t unixEpochTicks = 116444736000000000ULL;
			if (ticks <= unixEpochTicks) {
				return 0;
			}
			return static_cast<std::time_t>((ticks - unixEpochTicks) / 10000000ULL);
		}
#endif
		void FileEntry::QueryFile()
		{
			if (m_hasQueriedFile == false)
			{
#ifdef _WIN32
				WIN32_FILE_ATTRIBUTE_DATA ad;
				if (GetFileAttributesExW(UTF8ToWString(m_fullname).c_str(), GetFileExInfoStandard, &ad) == 0)
				{
					return;
				}
				m_dateCreate = FileTimeToUnixTime(ad.ftCreationTime);
				m_dateModified = FileTimeToUnixTime(ad.ftLastWriteTime);
				m_fileSize = (static_cast<uintmax_t>(ad.nFileSizeHigh) << 32) | ad.nFileSizeLow;
#else
				std::error_code error;
				auto path = std::filesystem::u8path(m_fullname);
				auto writeTime = std::filesystem::last_write_time(path, error);
				if (error) {
					return;
				}
				auto systemTime = std::chrono::system_clock::now() + (writeTime - std::filesystem::file_time_type::clock::now());
				m_dateModified = std::chrono::system_clock::to_time_t(systemTime);
				m_fileSize = std::filesystem::file_size(path, error);
				if (error) {
					return;
				}
#endif

				m_hasQueriedFile = true;
			}
		}

		std::time_t FileEntry::DateModified() {
			QueryFile();
			return m_dateModified;
		}

#ifdef _WIN32
		std::time_t FileEntry::DateCreated() {
			QueryFile();
			return m_dateCreate;
		}
#endif

		FileInt FileEntry::FileSize() {
			QueryFile();
			return m_fileSize;
		}

		Img::Image::Ptr FileEntry::Image() {
			if (m_image.get() == 0) {
				m_image = std::make_shared<Img::Image>();
			}

			return m_image;
		}

		const std::string& FileEntry::Name() const {
			return m_fullname;
		}

		FileEntry::FileEntry(std::string fullname):
			m_fullname(fullname)
		{}

		void FileEntry::Rename(const std::string& newName) {
			m_fullname = newName;
		}
	}
}