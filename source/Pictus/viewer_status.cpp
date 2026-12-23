#include "viewer_status.h"

#include "app_types.h"
#include "illa/image.h"
#include "orz/geom.h"
#include "orz/intl.h"

#include <sstream>

#include <boost/date_time/c_local_time_adjustor.hpp>
#include <boost/date_time/posix_time/posix_time.hpp>
#include <boost/format.hpp>

namespace App {
	namespace ViewerStatus {
		namespace {
			const FileInt FileSizeDivider = 10;
		}

		std::string FormatMemoryUsage(FileInt size) {
			FileInt alloc = size * FileSizeDivider;
			FileInt kbSize = alloc >> 10;
			FileInt mbSize = kbSize >> 10;
			FileInt gbSize = mbSize >> 10;

			if (gbSize > FileSizeDivider) {
				return ToAString(gbSize / static_cast<float>(FileSizeDivider)) + " " + Intl::GetString(SIDUnitGB);
			}
			if (mbSize > FileSizeDivider) {
				return ToAString(mbSize / static_cast<float>(FileSizeDivider)) + " " + Intl::GetString(SIDUnitMB);
			}
			if (kbSize > FileSizeDivider) {
				return ToAString(kbSize / static_cast<float>(FileSizeDivider)) + " " + Intl::GetString(SIDUnitKB);
			}
			return ToAString(alloc / static_cast<float>(FileSizeDivider)) + " " + Intl::GetString(SIDUnitB);
		}

		std::string FormatLoadProgress(const Img::Image* image) {
			if (image == nullptr || (image->IsHeaderInformationValid() == false && image->IsFinished())) {
				return "";
			}

			if (image->IsFinished()) {
				return (boost::format(Intl::GetString(SIDStatusbarLoadTime)) % ToAString(image->LoadTime() / 1000.0f)).str();
			}

			return Intl::GetString(SIDStatusbarLoading);
		}

		std::string FormatImageResolution(const Img::Image* image) {
			if (!image || (image->IsHeaderInformationValid() == false && image->IsFinished())) {
				return "";
			}

			Geom::SizeInt sz = image->GetTransformedSize();
			if (IsPositive(sz)) {
				return ToAString(sz.Width) + "x" + ToAString(sz.Height);
			}

			return "";
		}

		std::string FormatLastModified(std::time_t date) {
			std::stringstream ss;
			if (date != 0) {
				typedef boost::date_time::c_local_adjustor<boost::posix_time::ptime> local_adj;
				auto pt = boost::posix_time::from_time_t(date);
				auto localdate = local_adj::utc_to_local(pt);

				auto* facet = new boost::posix_time::time_facet("%Y-%m-%d %H:%M");
				ss.imbue(std::locale(std::locale(), facet));
				ss << localdate;
			}
			return ss.str();
		}
	}
}
