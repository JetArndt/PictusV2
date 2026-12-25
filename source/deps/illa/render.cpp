#include "render.h"
#include "surface.h"
#include "filter.h"
#include "rust_illa.h"

namespace Geom {
	RectInt RotateRect(const RectInt& rectToRotate, const SizeInt& boundaries, Filter::RotationAngle angle) {
		int32_t left = 0;
		int32_t top = 0;
		int32_t width = 0;
		int32_t height = 0;
		const int32_t ok = pictus_rotate_rect(
			rectToRotate.Left(),
			rectToRotate.Top(),
			rectToRotate.Width(),
			rectToRotate.Height(),
			boundaries.Width,
			boundaries.Height,
			static_cast<int32_t>(angle),
			&left,
			&top,
			&width,
			&height);
		if (!ok) {
			DO_THROW(Err::Unsupported, "Rotation method not yet implemented");
		}
		return RectInt(PointInt(left, top), SizeInt(width, height));
	}
}

namespace Img {
	void RenderToBuffer(Filter::FilterBuffer& dest, const Filter::FilterBuffer& source, Format fmt, const Geom::RectInt& region, const Properties& props) {
		using namespace Geom;

		// Apply rotation to coordinates
		auto rotatedSize = Filter::CalculateUnzoomedSize(source.Dimensions, props.FinalAngle());
		rotatedSize = RoundCast(rotatedSize * props.Zoom);

		RectInt dstRect = RotateRect(region, rotatedSize, props.FinalAngle());
		if ((dstRect.Top() < 0) || (dstRect.Left() < 0)) {
			DO_THROW(Err::CriticalError, "Rotated region is invalid (top-left off image).");
		}

		bool isInplace;
		Geom::SizeInt queriedDestinationSize;
		Filter::Transformation::QuerySizeRotateFixed(dest, props.FinalAngle(), &queriedDestinationSize, &isInplace);

		std::unique_ptr<uint8_t[]> tempBuf;

		Filter::FilterBuffer intermediate(dest);

		if(!isInplace) {
			int toAllocate = Area(dstRect.Dimensions()) * 4;
			tempBuf.reset(new uint8_t[toAllocate]);

			intermediate.BufferData = tempBuf.get();
			intermediate.Stride = dstRect.Width() * 4;
			intermediate.Dimensions = dstRect.Dimensions();
		}

		Filter::Scale::AutoFilter(props.ResampleFilter, source, intermediate, dstRect, fmt, props.Zoom);

		RectInt fullImageArea(PointInt(0, 0), intermediate.Dimensions);

		Filter::Adjust::Gamma(intermediate, intermediate, fullImageArea, PointInt(0,0), props.Gamma);
		Filter::Adjust::BrightnessContrast(intermediate, intermediate, fullImageArea, PointInt(0,0), props.Brightness, props.Contrast);

		if (!props.RetainAlpha && HasAlpha(fmt)) {
			Filter::Alpha::SolidColor(intermediate, intermediate, fullImageArea, PointInt(0, 0), props.BackgroundColor);
		}


		if (isInplace) {
			intermediate.Dimensions = dstRect.Dimensions();
			Filter::Transformation::RotateFixed(intermediate, intermediate, RectInt(PointInt(0, 0), intermediate.Dimensions), PointInt(0, 0), props.FinalAngle());
		}
		else {
			Filter::Transformation::RotateFixed(intermediate, dest, RectInt(PointInt(0, 0), intermediate.Dimensions), PointInt(0, 0), props.FinalAngle());
		}
	}
}
