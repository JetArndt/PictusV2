#include "filter.h"
#include "filter_rust.h"

namespace Filter {
	namespace Alpha {
		void Crossblend(const FilterBuffer& a, Geom::PointInt topLeftA, const FilterBuffer& b, Geom::PointInt topLeftB, Geom::SizeInt sourceAreaSize, FilterBuffer& dest, Geom::PointInt& destTopLeft) {
			if (a.BufferData == nullptr || b.BufferData == nullptr || dest.BufferData == nullptr) {
				DO_THROW(Err::InvalidParam, "Null buffer not allowed.");
			}

			pictus_crossblend(
				a.BufferData,
				a.Stride,
				b.BufferData,
				b.Stride,
				dest.BufferData,
				dest.Stride,
				topLeftA.X,
				topLeftA.Y,
				topLeftB.X,
				topLeftB.Y,
				destTopLeft.X,
				destTopLeft.Y,
				sourceAreaSize.Width,
				sourceAreaSize.Height);
		}
	}
}

