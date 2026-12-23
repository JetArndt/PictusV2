#ifndef PICTUS_VIEWER_STATUS_H
#define PICTUS_VIEWER_STATUS_H

#include <ctime>
#include <string>

#include "orz/types.h"

namespace Img {
	class Image;
}

namespace App {
	namespace ViewerStatus {
		std::string FormatMemoryUsage(FileInt size);
		std::string FormatLoadProgress(const Img::Image* image);
		std::string FormatImageResolution(const Img::Image* image);
		std::string FormatLastModified(std::time_t date);
	}
}

#endif
