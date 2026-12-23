#include "filter.h"
#include "filter_int.h"
#include "filter_rust.h"
#include "lut_gamma.h"
#include "config.h"

namespace Filter {
	using namespace Geom;

	static const int GammaZero=64;

	void Adjust::Gamma(const FilterBuffer& source, FilterBuffer& dest, const Geom::RectInt& sourceRegion, const Geom::PointInt& destPos, const int gamma) {
		if (gamma == 10) {
			return;
		}

		ValidateBuffers(source, dest);

		if (gamma < Img::MinGamma || gamma > Img::MaxGamma) {
			DO_THROW(Err::InvalidParam, "Gamma out of bounds.");
		}

		const auto region = ClipRegionToBuffers(sourceRegion, destPos, source, dest);
		const uint8_t* gammaTable = c_gamma[gamma - Img::MinGamma];
		pictus_gamma(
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
			gammaTable);
	}
}
