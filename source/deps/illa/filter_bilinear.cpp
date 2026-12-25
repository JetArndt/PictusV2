#include "filter_bilinear.h"
#include "filter_int.h"
#include "filter_rust.h"
#include <algorithm>

#define BSHIFT 11
#define BMUL 2048

namespace Filter {
	namespace Scale {
		namespace Internal {
			void set_contrib(std::vector<Contrib>& contrib, uint32_t i, uint32_t max_i, uint32_t max_coord, uint32_t ofs) {
				uint32_t floor = ofs >> BSHIFT;

				if (i < max_i) {
					contrib[i].floor = floor;
					if ((contrib[i].floor + 1) >= max_coord) {
						contrib[i].floor = std::max<uint32_t>(2, max_coord) - 2;
						ofs = (contrib[i].floor << BSHIFT) + BMUL - 2;
					}
				}

				contrib[i].frac = ofs - (contrib[i].floor << BSHIFT);
				contrib[i].frac_inv = BMUL - contrib[i].frac;
			}
		}

		void Bilinear(const FilterBuffer& source, FilterBuffer& dest, const Geom::RectInt& region, Img::Format format, float zoom) {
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

			pictus_bilinear(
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
				source.Palette.Data(),
				zoom);
		}
	}
}
