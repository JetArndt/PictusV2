#include "filter.h"
#include "filter_int.h"

namespace Filter {
	void Alpha::IndexedColorKey( const FilterBuffer& source, FilterBuffer& dest, const Geom::RectInt& sourceRegion, const Geom::PointInt& destPos, Img::Format sourceFormat, uint8_t colorKeyIndex ) {
		ValidateBuffers(source, dest);

		if (sourceFormat != Img::Format::Index8) {
			DO_THROW(Err::InvalidParam, "Surface format must be indexed.");
		}

		const auto region = ClipRegionToBuffers(sourceRegion, destPos, source, dest);
		const int x1 = region.Left();
		const int x2 = region.Right();
		const int y1 = region.Top();
		const int y2 = region.Bottom();

		uint8_t* sourceCurrentScanlinePtr = source.BufferData;
		uint8_t* destCurrentScanlinePtr = dest.BufferData + destPos.X * 4 + destPos.Y * dest.Stride;

		for (int y = y1; y < y2; ++y) {
			uint8_t* sourceCurrentPixelPtr	= reinterpret_cast<uint8_t*>(sourceCurrentScanlinePtr);
			uint32_t* destCurrentPixelPtr	= reinterpret_cast<uint32_t*>(destCurrentScanlinePtr);

			for(int x = x1; x < x2; ++x) {
				uint8_t sp = *(sourceCurrentPixelPtr++);
				if (sp != colorKeyIndex) {
					*destCurrentPixelPtr = Img::ToARGBDWORD(source.Palette.Color(sp));
				}

				destCurrentPixelPtr++;
			}
			sourceCurrentScanlinePtr += source.Stride;
			destCurrentScanlinePtr += dest.Stride;
		}
	}
}
