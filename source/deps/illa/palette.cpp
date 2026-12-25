#include "palette.h"
#include "color.h"
#include "rust_illa.h"
#include "orz/exception.h"
#include <cstring>

namespace Img
{
	void Palette::Color(int index, const Img::Color& col)
	{
		if (index > 255)
		{
			DO_THROW(Err::InvalidParam, "Color index out of bounds (> 255)");
		}

		if (index < 0)
		{
			DO_THROW(Err::InvalidParam, "Color index out of bounds (< 0)");
		}

		m_colors[index] = col;
	}

	const Img::Color& Palette::Color(int index) const
	{
		if (index > 255)
		{
			DO_THROW(Err::InvalidParam, "Color index out of bounds (> 255)");
		}

		if (index < 0)
		{
			DO_THROW(Err::InvalidParam, "Color index out of bounds (< 0)");
		}

		return m_colors[index];
	}

	Palette Grayscale(int minEntry, int maxEntry)
	{
		Palette pal;
		PictusColorI32 colors[256];
		pictus_grayscale_palette(minEntry, maxEntry, colors);
		std::memcpy(pal.DataMutable(), colors, sizeof(colors));
		return pal;
	}

	bool operator==(const Palette& lhs, const Palette& rhs) {
		return pictus_palette_equal(
			reinterpret_cast<const PictusColorI32*>(lhs.Data()),
			reinterpret_cast<const PictusColorI32*>(rhs.Data())) != 0;
	}
}
