#include "color.h"
#include "color_conv.h"
#include "rust_illa.h"
#include <algorithm>

namespace Img {

	Color::Color(int cA, int cR, int cG, int cB) :A(cA), R(cR), G(cG), B(cB)
	{

	}

	Img::Color Color::FromDWord(uint32_t dw)
	{
		PictusColorI32 c;
		pictus_color_from_dword(dw, &c);
		return Color(c.a, c.r, c.g, c.b);
	}

	Img::Color Color::FromInvertedCMYK(uint32_t c, uint32_t m, uint32_t y, uint32_t k)
	{
		PictusColorI32 color;
		pictus_color_from_inverted_cmyk(c, m, y, k, &color);
		return Color(color.a, color.r, color.g, color.b);
	}

	uint32_t Color::ToDWord() const
	{
		return pictus_color_to_dword(A, R, G, B);
	}

	std::basic_ostream<char>& operator<<(std::basic_ostream<char>& in, const Color& c)
	{
		in << "(" << (int)c.A << ", " << (int)c.R << ", " << (int)c.G << ", " << (int)c.B << ")";
		return in;
	}

	HLSTriplet RGB_HLS(uint8_t r, uint8_t g, uint8_t b)
	{
		PictusHlsTriplet t;
		pictus_rgb_to_hls(r, g, b, &t);
		return HLSTriplet(t.h, t.l, t.s);
	}

	bool operator!=(const Color& lhs, const Color& rhs)
	{
		return !(lhs == rhs);
	}

	bool operator==(const Color& lhs, const Color& rhs)
	{
		PictusColorI32 left = { lhs.A, lhs.R, lhs.G, lhs.B };
		PictusColorI32 right = { rhs.A, rhs.R, rhs.G, rhs.B };
		return pictus_color_equal(&left, &right) != 0;
	}

	uint8_t HueToRGB(float m1, float m2, float hue)
	{
		return pictus_hue_to_rgb(m1, m2, hue);
	}

	Img::Color HLS_RGB(float h, float l, float s)
	{
		PictusColorI32 color;
		pictus_hls_to_rgb(h, l, s, &color);
		return Color(color.a, color.r, color.g, color.b);
	}

	Img::Color HLS_RGB(HLSTriplet& hls)
	{
		return HLS_RGB(hls.H, hls.L, hls.S);
	}

	Img::Color HLS(float h, float l, float s)
	{
		return Img::Color(HLS_RGB(h, l, s));
	}

	HLSTriplet::HLSTriplet()
	{

	}

	HLSTriplet::HLSTriplet(const float _H, const float _L, const float _S) :H(_H), L(_L), S(_S)
	{

	}

}
