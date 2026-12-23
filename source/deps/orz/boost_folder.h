#ifndef ORZ_BOOST_FOLDER_H
#define ORZ_BOOST_FOLDER_H

#include "folder_types.h"
#include <filesystem>
#include <mutex>

namespace IO {
	class BoostFolder {
	public:
		BoostFolder() = default;
		BoostFolder(const BoostFolder&) = delete;
		BoostFolder& operator=(const BoostFolder&) = delete;

		bool Path(const std::string& filename);
		std::string Path() const;

		std::filesystem::directory_iterator CreateIterator() const;
		IO::FileList CurrentContents() const;

	private:
		mutable std::mutex m_mxCall;
		std::string m_path;
	};

	typedef BoostFolder Folder;
}

#endif
