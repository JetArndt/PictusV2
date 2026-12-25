#include "filter_int.h"
#include "rust_illa.h"
#include "orz/exception.h"

#include <algorithm>

namespace Filter {
	void ValidateBuffers(const FilterBuffer& source, const FilterBuffer& dest) {
		if (pictus_validate_buffers(source.BufferData, dest.BufferData) == 0) {
			DO_THROW(Err::InvalidParam, "Null buffer not allowed.");
		}
	}

	Geom::RectInt ClipRegionToBuffers(const Geom::RectInt& sourceRegion, const Geom::PointInt& destPos, const FilterBuffer& source, const FilterBuffer& dest) {
		int32_t left = 0;
		int32_t top = 0;
		int32_t right = 0;
		int32_t bottom = 0;
		pictus_clip_region_to_buffers(
			sourceRegion.Left(),
			sourceRegion.Top(),
			sourceRegion.Right(),
			sourceRegion.Bottom(),
			destPos.X,
			destPos.Y,
			source.Dimensions.Width,
			source.Dimensions.Height,
			dest.Dimensions.Width,
			dest.Dimensions.Height,
			&left,
			&top,
			&right,
			&bottom);
		return Geom::RectInt(Geom::PointInt(left, top), Geom::PointInt(right, bottom));
	}

	Geom::RectInt CropResampleRegions(const Geom::RectInt& region, const Geom::SizeInt& srcDims, const Geom::SizeInt& dstDims, float zoom) {
		int32_t left = 0;
		int32_t top = 0;
		int32_t right = 0;
		int32_t bottom = 0;
		pictus_crop_resample_regions(
			region.Left(),
			region.Top(),
			region.Right(),
			region.Bottom(),
			srcDims.Width,
			srcDims.Height,
			dstDims.Width,
			dstDims.Height,
			zoom,
			&left,
			&top,
			&right,
			&bottom);
		return Geom::RectInt(Geom::PointInt(left, top), Geom::PointInt(right, bottom));
	}
}
