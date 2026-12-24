#include "filter.h"
#include "filter_rust.h"

namespace Filter {
	namespace Alpha {
		void SetAlpha(const FilterBuffer& source, int alpha) {
			if (source.BufferData == nullptr) {
				DO_THROW(Err::InvalidParam, "Null buffer not allowed.");
			}

			pictus_set_alpha(
				source.BufferData,
				source.Stride,
				source.Dimensions.Width,
				source.Dimensions.Height,
				alpha);
		}
	}
}
