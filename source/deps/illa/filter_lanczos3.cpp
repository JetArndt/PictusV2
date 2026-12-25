#include "filter_int.h"
#include "rust_illa.h"

namespace Filter {
	namespace Scale {
		void Lanczos3(const FilterBuffer& source, FilterBuffer& dest, const Geom::RectInt& region, Img::Format format, float zoom) {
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

			pictus_lanczos3(
				source.BufferData,
				source.Stride,
				source.Dimensions.Width,
				source.Dimensions.Height,
				dest.BufferData,
				dest.Stride,
				region.Left(),
				region.Top(),
				region.Width(),
				region.Height(),
				static_cast<int32_t>(format),
				reinterpret_cast<const PictusColorI32*>(source.Palette.Data()),
				zoom);
		}
	}
}
