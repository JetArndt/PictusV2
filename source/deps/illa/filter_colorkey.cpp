#include "filter.h"
#include "filter_int.h"
#include "filter_rust.h"

namespace Filter {
	void Alpha::IndexedColorKey( const FilterBuffer& source, FilterBuffer& dest, const Geom::RectInt& sourceRegion, const Geom::PointInt& destPos, Img::Format sourceFormat, uint8_t colorKeyIndex ) {
		ValidateBuffers(source, dest);

		if (sourceFormat != Img::Format::Index8) {
			DO_THROW(Err::InvalidParam, "Surface format must be indexed.");
		}

		const auto region = ClipRegionToBuffers(sourceRegion, destPos, source, dest);
		pictus_indexed_color_key(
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
			source.Palette.Data(),
			colorKeyIndex);
	}
}
