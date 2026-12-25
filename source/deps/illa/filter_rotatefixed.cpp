#include "filter_int.h"
#include "filter_rust.h"

namespace Filter {
	namespace Transformation {
		bool IsInplace(RotationAngle angle) {
			switch (angle) {
			case RotationAngle::RotateDefault:
			case RotationAngle::FlipX:
			case RotationAngle::FlipY:
			case RotationAngle::Rotate180:
				return true;
			}
			return false;
		}

		void QuerySizeRotateFixed(const FilterBuffer& source, RotationAngle angle, Geom::SizeInt* requiredSize, bool* supportInPlace) {
			bool doSupport = true;
			Geom::SizeInt reqSize = source.Dimensions;

			switch (angle) {
			case RotationAngle::RotateDefault:
			case RotationAngle::FlipX:
			case RotationAngle::FlipY:
			case RotationAngle::Rotate180:
				break;

			default:
				doSupport = false;
				reqSize = source.Dimensions.Flipped();
				break;
			}

			if (supportInPlace) {
				*supportInPlace = doSupport;
			}

			if (requiredSize) {
				*requiredSize = reqSize;
			}
		}

		void RotateFixed(const FilterBuffer& source, FilterBuffer& dest, const Geom::RectInt& region, const Geom::PointInt& destTopLeft, RotationAngle angle) {
			if (source.BufferData == nullptr || dest.BufferData == nullptr) {
				DO_THROW(Err::InvalidParam, "Null buffer not allowed.");
			}

			const bool sameBuffer = source.BufferData == dest.BufferData;

			switch (angle) {
			case Filter::RotationAngle::RotateDefault:
				if (!sameBuffer) {
					DO_THROW(Err::InvalidParam, "Operation not yet supported (inplace non-rotation)");
				}
				break;
			case Filter::RotationAngle::FlipX:
				if (sameBuffer && (region.TopLeft() != destTopLeft)) {
					DO_THROW(Err::InvalidParam, "Inplace mirroring requires matching regions.");
				}
				break;
			case Filter::RotationAngle::FlipY:
				if (sameBuffer && (region.TopLeft() != destTopLeft)) {
					DO_THROW(Err::InvalidParam, "Inplace flipping requires matching regions.");
				}
				break;
			case Filter::RotationAngle::Rotate90:
			case Filter::RotationAngle::Rotate270:
				if (sameBuffer) {
					DO_THROW(Err::InvalidParam, "Inplace rotation not supported.");
				}
				break;
			case Filter::RotationAngle::Rotate180:
				if (sameBuffer && (region.TopLeft() != destTopLeft)) {
					DO_THROW(Err::InvalidParam, "Inplace mirroring requires matching regions.");
				}
				break;
			default:
				DO_THROW(Err::InvalidParam, "Rotation angle not supported:" + ToAString(angle));
			}

			pictus_rotate_fixed(
				source.BufferData,
				source.Stride,
				dest.BufferData,
				dest.Stride,
				region.Left(),
				region.Top(),
				region.Width(),
				region.Height(),
				destTopLeft.X,
				destTopLeft.Y,
				static_cast<int32_t>(angle));
		}
	}
}
