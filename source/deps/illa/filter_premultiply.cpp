#include "filter.h"
#include "filter_rust.h"

namespace Filter {
	namespace Alpha {
		void PremultiplyAlphaBuffer(const FilterBuffer& source) {
			if (source.BufferData == nullptr) {
				DO_THROW(Err::InvalidParam, "Null buffer not allowed.");
			}

			pictus_premultiply_alpha(
				source.BufferData,
				source.Stride,
				source.Dimensions.Width,
				source.Dimensions.Height);
		}
	}
}
