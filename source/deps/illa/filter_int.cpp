#include "filter_int.h"
#include "orz/exception.h"

#include <algorithm>

namespace Filter {
	void ValidateBuffers(const FilterBuffer& source, const FilterBuffer& dest) {
		if (source.BufferData == nullptr || dest.BufferData == nullptr) {
			DO_THROW(Err::InvalidParam, "Null buffer not allowed.");
		}
	}

	Geom::RectInt ClipRegionToBuffers(const Geom::RectInt& sourceRegion, const Geom::PointInt& destPos, const FilterBuffer& source, const FilterBuffer& dest) {
		int y1 = std::max(0, sourceRegion.Top());
		int y2 = std::min(source.Dimensions.Height, sourceRegion.Bottom());
		int x1 = std::max(0, sourceRegion.Left());
		int x2 = std::min(source.Dimensions.Width, sourceRegion.Right());

		if (destPos.X < 0) {
			x1 = std::max(x1, -destPos.X);
		}
		if (destPos.Y < 0) {
			y1 = std::max(y1, -destPos.Y);
		}
		if ((x2 + destPos.X) > dest.Dimensions.Width) {
			x2 = dest.Dimensions.Width - destPos.X;
		}
		if ((y2 + destPos.Y) > dest.Dimensions.Height) {
			y2 = dest.Dimensions.Height - destPos.Y;
		}
		if (x2 <= x1 || y2 <= y1) {
			return Geom::RectInt(Geom::PointInt(x1, y1), Geom::PointInt(x1, y1));
		}

		return Geom::RectInt(Geom::PointInt(x1, y1), Geom::PointInt(x2, y2));
	}

	int crop_value(int value, float zoom, int cap) {
		if (static_cast<int>(0.5f + value / zoom) > cap)
			return static_cast<int>(0.5f + cap * zoom);

		return value;
	}

	Geom::RectInt CropResampleRegions(const Geom::RectInt& region, const Geom::SizeInt& srcDims, const Geom::SizeInt& dstDims, float zoom) {
		int x1 = std::max(0, region.Left());
		int x2 = std::min(dstDims.Width + x1, region.Right());
		int y1 = std::max(0, region.Top());
		int y2 = std::min(dstDims.Height + y1, region.Bottom());

		x1 = crop_value(x1, zoom, srcDims.Width);
		x2 = crop_value(x2, zoom, srcDims.Width);
		y1 = crop_value(y1, zoom, srcDims.Height);
		y2 = crop_value(y2, zoom, srcDims.Height);

		return Geom::RectInt(Geom::PointInt(x1, y1), Geom::PointInt(x2, y2));
	}
}
