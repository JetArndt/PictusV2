#include "bitconvert.h"
#include "rust_orz.h"
#include "exception.h"
#include "types.h"

namespace Util {
	void BitsToBytes(uint8_t* dest, const uint8_t* source, uint32_t numBits) {
		pictus_bits_to_bytes(dest, source, numBits);
	}

	void CrumbsToBytes(uint8_t* dest, const uint8_t* source, uint32_t numCrumbs) {
		pictus_crumbs_to_bytes(dest, source, numCrumbs);
	}

	void NibblesToBytes(uint8_t* dest, const uint8_t* source, uint32_t numNibbles) {
		pictus_nibbles_to_bytes(dest, source, numNibbles);
	}

	void ConvertToBytes(uint8_t* dest, const uint8_t* source, uint32_t sourceBitDepth, uint32_t numSourceWords) {
		if (sourceBitDepth < 1 || sourceBitDepth > 8) {
			DO_THROW(Err::Unsupported, "Unsupported word size: " + ToAString(sourceBitDepth));
		}
		if (!source) {
			DO_THROW(Err::CriticalError, "Couldn't insert source data into conversion stream.");
		}
		if (!dest) {
			DO_THROW(Err::CriticalError, "Couldn't convert data.");
		}
		if (pictus_convert_to_bytes(dest, source, sourceBitDepth, numSourceWords) == 0) {
			DO_THROW(Err::CriticalError, "Couldn't convert data.");
		}
	}
}
