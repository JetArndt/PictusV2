#include "filter.h"
#include "filter_int.h"
#include "filter_rust.h"

namespace Filter {
	namespace Alpha {
		void SolidColor(const FilterBuffer& source, FilterBuffer& dest, const Geom::RectInt& sourceRegion, const Geom::PointInt& destPos, const Img::Color& bgr) {
			ValidateBuffers(source, dest);

			const auto region = ClipRegionToBuffers(sourceRegion, destPos, source, dest);
			const uint32_t bgrDW = Img::ToARGBDWORD(bgr);
			pictus_solid_color(
				source.BufferData,
				source.Stride,
				dest.BufferData,
				dest.Stride,
				region.Left(),
				region.Top(),
				region.Right(),
				region.Bottom(),
				destPos.X,
				destPos.Y,
				bgrDW);
		}
	}
}
