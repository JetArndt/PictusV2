#include "types.h"
#include "config.h"

#include "orz/types.h"
#include "rust_illa.h"

#include <sstream>

namespace Filter {
	Geom::SizeInt CalculateUnzoomedSize(Geom::SizeInt defaultDims, RotationAngle angle) {
		int32_t width = 0;
		int32_t height = 0;
		pictus_calculate_unzoomed_size(
			defaultDims.Width,
			defaultDims.Height,
			static_cast<int32_t>(angle),
			&width,
			&height);
		return Geom::SizeInt(width, height);
	}

	std::basic_ostream<char>& operator<<(std::basic_ostream<char>& in, const Filter::Mode& m)
	{
		switch (m)
		{
			case Mode::Undefined:
				in << "Undefined";
				break;
			case Mode::DirectCopy:
				in << "Direct copy";
				break;
			case Mode::NearestNeighbor:
				in << "Nearest neighbor";
				break;
			case Mode::Bilinear:
				in << "Bilinear";
				break;
			case Mode::Lanczos3:
				in << "Lanczos3";
				break;
			case Mode::Num:
				in << "NUM";
				break;
			default:
				in << "INVALID";
				break;
		}
		return in;
	}
}


namespace Img {
	uint8_t EstimatePixelSize(Format sf) {
		return pictus_estimate_pixel_size(static_cast<int32_t>(sf));
	}

	bool HasAlpha(Format sf) {
		return pictus_has_alpha(static_cast<int32_t>(sf)) != 0;
	}

	Filter::RotationAngle RotateRight(Filter::RotationAngle in)
	{
		const int32_t result = pictus_rotate_right(static_cast<int32_t>(in));
		if (result < 0) {
			DO_THROW(Err::InvalidParam, "(Img::RotateRight) Input angle not valid");
		}
		return static_cast<Filter::RotationAngle>(result);
	}

	Filter::RotationAngle RotateLeft(Filter::RotationAngle in) {
		const int32_t result = pictus_rotate_left(static_cast<int32_t>(in));
		if (result < 0) {
			DO_THROW(Err::InvalidParam, "(Img::RotateRight) Input angle not valid");
		}
		return static_cast<Filter::RotationAngle>(result);
	}

	Filter::RotationAngle Mirror(Filter::RotationAngle in) {
		const int32_t result = pictus_mirror(static_cast<int32_t>(in));
		if (result < 0) {
			DO_THROW(Err::InvalidParam, "Unrecognized angle");
		}
		return static_cast<Filter::RotationAngle>(result);
	}

	Filter::RotationAngle Flip(Filter::RotationAngle in) {
		const int32_t result = pictus_flip(static_cast<int32_t>(in));
		if (result < 0) {
			DO_THROW(Err::InvalidParam, "Unrecognized angle");
		}
		return static_cast<Filter::RotationAngle>(result);
	}

	Filter::RotationAngle Properties::FinalAngle() const
	{
		const int32_t result = pictus_final_angle(
			static_cast<int32_t>(RequestedAngle),
			static_cast<int32_t>(MetaAngle));
		if (result < 0) {
			DO_THROW(Err::InvalidCall, "(Properties::FinalAngle) Unhandled angle state.");
		}
		return static_cast<Filter::RotationAngle>(result);
	}

	Properties::Properties() :
		Brightness{ 0 },
		Contrast{ ContrastStep },
		Gamma{ 10 },
		ResampleFilter{ Filter::Mode::NearestNeighbor },
		RetainAlpha{ false },
		BackgroundColor{ 0xff, 0xff, 0xff, 0xff },
		Zoom{ 1.0f },
		RequestedAngle{ Filter::RotationAngle::RotateDefault },
		MetaAngle{ Filter::RotationAngle::RotateDefault }
	{}
}

std::string ToAString(const Img::Format& imgFormat) {
	std::stringstream ss;
	ss << imgFormat;
	return ss.str();
}

std::basic_ostream<char>& operator<<(std::basic_ostream<char>& in, const Filter::RotationAngle& c) {
	switch (c) {
	case Filter::RotationAngle::FlipX:
		in << "FlipX";
		break;
	case Filter::RotationAngle::FlipY:
		in << "FlipY";
		break;
	case Filter::RotationAngle::Rotate90:
		in << "Rotate90";
		break;
	case Filter::RotationAngle::Rotate180:
		in << "Rotate180";
		break;
	case Filter::RotationAngle::Rotate270:
		in << "Rotate270";
		break;
	case Filter::RotationAngle::RotateDefault:
		in << "RotateDefault";
		break;
	case Filter::RotationAngle::RotateUndefined:
		in << "RotateUndefined";
		break;
	default:
		in << "Unknown(" << static_cast<int>(c) << ")";
		break;
	}
	return in;
}

std::string ToAString(const Filter::RotationAngle& angle) {
	std::stringstream ss;
	ss << angle;
	return ss.str();
}

namespace Img
{
	std::basic_ostream<char>& operator<<(std::basic_ostream<char>& in, const Img::Format& fmt) {
		switch (fmt) {
		case Img::Format::Undefined:
			in << "Undefined";
			break;
		case Img::Format::ARGB8888:
			in << "ARGB8888";
			break;
		case Img::Format::XRGB8888:
			in << "XRGB8888";
			break;
		case Img::Format::ARGB1555:
			in << "ARGB1555";
			break;
		case Img::Format::XRGB1555:
			in << "XRGB1555";
			break;
		case Img::Format::RGB565:
			in << "RGB565";
			break;
		case Img::Format::Index8:
			in << "Indexed8";
			break;
		default:
			in << "Unknown(" << static_cast<int>(fmt) << ")";
			break;
		}
		return in;
	}
}
