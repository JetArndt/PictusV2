#include "boost_folder.h"
#include "exception.h"
#include "fileops.h"
#include "types.h"
#include <iterator>

namespace IO {
	bool BoostFolder::Path(const std::string& path) {
		std::lock_guard<std::mutex> l(m_mxCall);

		if (!IO::DoPathExist(path)) {
			return false;
		}
		m_path = path;

		return true;
	}

	std::string BoostFolder::Path() const {
		std::lock_guard<std::mutex> l(m_mxCall);
		return m_path;
	}

	FileList BoostFolder::CurrentContents() const {
		auto iter = CreateIterator();
		FileList files;
		std::error_code ec;

		for (auto x = iter; x != std::filesystem::directory_iterator(); x.increment(ec)) {
			try
			{
				FolderEntry toRet;

				std::error_code statusError;
				if (x->is_directory(statusError)) {
					toRet.Type = TypeFolder;
				}
				if (x->is_regular_file(statusError)) {
					toRet.Type = TypeFile;
				}

				toRet.Name = x->path().filename().u8string();
				files.push_back(toRet);
			}
			catch (const std::filesystem::filesystem_error&)
			{
				// Filesystem can throw exceptions for various reasons that are entirely uninteresting to us.
			}
			if (ec) {
				break;
			}
		}
		return files;
	}

	std::filesystem::directory_iterator BoostFolder::CreateIterator() const {
		std::lock_guard<std::mutex> l(m_mxCall);
		std::error_code error;
		auto iterator = std::filesystem::directory_iterator(std::filesystem::u8path(m_path), error);
		if (error) {
			return {};
		}
		return iterator;
	}
}
