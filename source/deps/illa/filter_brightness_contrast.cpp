#include "filter.h"
#include "filter_int.h"
#include "filter_rust.h"
#include "config.h"

namespace Filter {
	using namespace Geom;

	void Adjust::BrightnessContrast(const FilterBuffer& source, FilterBuffer& dest, const Geom::RectInt& sourceRegion, const Geom::PointInt& destPos, const int newBright, const int newContrast) {
		ValidateBuffers(source, dest);

		if (newBright == 0 && newContrast == Img::ContrastStep) {
			return;
		}

		const auto region = ClipRegionToBuffers(sourceRegion, destPos, source, dest);
		pictus_brightness_contrast(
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
			newBright,
			newContrast);
	}
}
