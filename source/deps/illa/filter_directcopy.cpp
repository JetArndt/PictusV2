#include "filter_int.h"
#include "filter_rust.h"

namespace Filter {
	namespace Scale {
		void DirectCopy(const FilterBuffer& source, FilterBuffer& dest, const Geom::RectInt& region, Img::Format format) {
			switch (format) {
				case Img::Format::ARGB8888:
				case Img::Format::XRGB8888:
				case Img::Format::ARGB1555:
				case Img::Format::XRGB1555:
				case Img::Format::RGB565:
				case Img::Format::Index8:
					break;
				default:
					DO_THROW(Err::InvalidParam, "Format not supported:" + ToAString(format));
			}

			pictus_direct_copy(
				source.BufferData,
				source.Stride,
				dest.BufferData,
				dest.Stride,
				region.Left(),
				region.Top(),
				region.Width(),
				region.Height(),
				static_cast<int32_t>(format),
				source.Palette.Data());
		}
	}
}
