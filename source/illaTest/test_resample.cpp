#include <UnitTest++/UnitTest++.h>
#include "illa/filter.h"

#include "share_filterbuffer.h"
#include "illa/filter_int.h"

using namespace Filter;
using Geom::RectInt;
using Geom::PointInt;
using Geom::SizeInt;
using namespace Tst;

SUITE(Filters_Resample)
{
	TEST(RegionCropping)
	{
		RectInt result = CropResampleRegions(
			RectInt(PointInt(0, 362), SizeInt(500, 253)),
			SizeInt(500, 250),
			SizeInt(500, 253),
			1.0f);

		CHECK(result.Height() == 0);
	}

	TEST_FIXTURE(ReferenceRotationFixture, Empty_Targets)
	{
		// Filter to empty targets. All of these should fail.
		m_bufferDestination.filterBuffer.BufferData = 0;

		for (auto i = 0; i < static_cast<int>(Mode::Num); i++) {
			CHECK_THROW(Scale::AutoFilter(Filter::Mode(i), m_bufferSource, m_bufferDestination.filterBuffer, m_regionDefault, Img::Format::ARGB8888, 1.0), Err::InvalidParam);
		}
	}

	TEST_FIXTURE(ReferenceRotationFixture, Empty_Sources)
	{
		// Filter from empty sources. All of these should fail.
		m_bufferSource.BufferData = 0;

		for (int i = 0; i < static_cast<int>(Mode::Num); i++)
			CHECK_THROW(Scale::AutoFilter(Filter::Mode(i), m_bufferSource, m_bufferDestination.filterBuffer, m_regionDefault, Img::Format::ARGB8888, 1.0), Err::InvalidParam);
	}

	TEST_FIXTURE(ReferenceRotationFixture, Invalid_Filters)
	{
		// Use invalid filters
		CHECK_THROW(Scale::AutoFilter(Mode::Undefined, m_bufferSource, m_bufferDestination.filterBuffer, m_regionDefault, Img::Format::ARGB8888, 1.3f), Err::InvalidParam);
		CHECK_THROW(Scale::AutoFilter(Mode::Num, m_bufferSource, m_bufferDestination.filterBuffer, m_regionDefault, Img::Format::ARGB8888, 1.3f), Err::InvalidParam);

		// Use invalid formats
		for (int i = 0; i < static_cast<int>(Mode::Num); i++)
		{
			auto m = Filter::Mode(i);
			CHECK_THROW(Scale::AutoFilter(m, m_bufferSource, m_bufferDestination.filterBuffer, m_regionDefault, Img::Format::Num, (m == Mode::DirectCopy ? 1.0f : 1.3f)), Err::InvalidParam);
			CHECK_THROW(Scale::AutoFilter(m, m_bufferSource, m_bufferDestination.filterBuffer, m_regionDefault, Img::Format(static_cast<int>(Img::Format::Num) + 3), (m == Mode::DirectCopy ? 1.0f : 1.3f)), Err::InvalidParam);
		}
	}

	TEST_FIXTURE(PaddedBuffersFixture, DirectCopy_NonMatchingStride)
	{
		Scale::AutoFilter(Mode::DirectCopy, m_bufferSource.filterBuffer, m_bufferDestination.filterBuffer, m_regionDefault, Img::Format::ARGB8888, 1.0f);
		CHECK_EQUAL(CheckPaddingUntouched(m_bufferDestination, DestinationPadding), true);
	}

	TEST_FIXTURE(PaddedBuffersFixture, Nearest_NonMatchingStride)
	{
		Scale::AutoFilter(Mode::NearestNeighbor, m_bufferSource.filterBuffer, m_bufferDestination.filterBuffer, m_regionDefault, Img::Format::ARGB8888, 2.0f);
		CHECK_EQUAL(CheckPaddingUntouched(m_bufferDestination, DestinationPadding), true);
	}

	TEST_FIXTURE(PaddedBuffersFixture, Bilinear_NonMatchingStride)
	{
		Scale::AutoFilter(Mode::Bilinear, m_bufferSource.filterBuffer, m_bufferDestination.filterBuffer, m_regionDefault, Img::Format::ARGB8888, 2.0f);
		CHECK_EQUAL(CheckPaddingUntouched(m_bufferDestination, DestinationPadding), true);
	}

	TEST(DirectCopy_ConvertsPackedFormats)
	{
		uint16_t src1555[] = { 0x7fff, 0x8000, 0x03e0, 0x001f };
		uint32_t dst1555[4] = {};
		FilterBuffer src, dst;
		src.Construct(SizeInt(2, 2), 2, reinterpret_cast<uint8_t*>(src1555), 4);
		dst.Construct(SizeInt(2, 2), 4, reinterpret_cast<uint8_t*>(dst1555), 8);
		Scale::AutoFilter(Mode::DirectCopy, src, dst, RectInt(PointInt(0, 0), SizeInt(2, 2)), Img::Format::ARGB1555, 1.0f);
		CHECK_EQUAL(0x00ffffffu, dst1555[0]);
		CHECK_EQUAL(0xff000000u, dst1555[1]);
		CHECK_EQUAL(0x0000ff00u, dst1555[2]);
		CHECK_EQUAL(0x000000ffu, dst1555[3]);

		uint16_t src565[] = { 0xf800, 0x07e0, 0x001f, 0x0000 };
		uint32_t dst565[4] = {};
		src.Construct(SizeInt(2, 2), 2, reinterpret_cast<uint8_t*>(src565), 4);
		dst.Construct(SizeInt(2, 2), 4, reinterpret_cast<uint8_t*>(dst565), 8);
		Scale::AutoFilter(Mode::DirectCopy, src, dst, RectInt(PointInt(0, 0), SizeInt(2, 2)), Img::Format::RGB565, 1.0f);
		CHECK_EQUAL(0xffff0000u, dst565[0]);
		CHECK_EQUAL(0xff00ff00u, dst565[1]);
		CHECK_EQUAL(0xff0000ffu, dst565[2]);
		CHECK_EQUAL(0xff000000u, dst565[3]);
	}

	TEST(DirectCopy_ConvertsIndexedPalette)
	{
		uint8_t srcIndexed[] = { 0, 1, 2, 0 };
		uint32_t dstIndexed[4] = {};
		Img::Palette palette;
		palette.Color(0, Img::Color(0x11, 0x22, 0x33, 0x44));
		palette.Color(1, Img::Color(0x55, 0x66, 0x77, 0x88));
		palette.Color(2, Img::Color(0x99, 0xaa, 0xbb, 0xcc));
		FilterBuffer src, dst;
		src.Construct(SizeInt(2, 2), 1, srcIndexed, 2, palette);
		dst.Construct(SizeInt(2, 2), 4, reinterpret_cast<uint8_t*>(dstIndexed), 8);
		Scale::AutoFilter(Mode::DirectCopy, src, dst, RectInt(PointInt(0, 0), SizeInt(2, 2)), Img::Format::Index8, 1.0f);
		CHECK_EQUAL(0x11223344u, dstIndexed[0]);
		CHECK_EQUAL(0x55667788u, dstIndexed[1]);
		CHECK_EQUAL(0x99aabbccu, dstIndexed[2]);
		CHECK_EQUAL(0x11223344u, dstIndexed[3]);
	}

	TEST(Bilinear_SinglePixelProducesConstantOutput)
	{
		uint32_t srcData[] = { 0x11223344 };
		uint32_t dstData[16] = {};
		FilterBuffer src, dst;
		src.Construct(SizeInt(1, 1), 4, reinterpret_cast<uint8_t*>(srcData), 4);
		dst.Construct(SizeInt(4, 4), 4, reinterpret_cast<uint8_t*>(dstData), 16);
		Scale::AutoFilter(Mode::Bilinear, src, dst, RectInt(PointInt(0, 0), SizeInt(4, 4)), Img::Format::ARGB8888, 2.0f);
		for (int y = 0; y < 2; ++y) {
			for (int x = 0; x < 2; ++x) {
				CHECK_EQUAL(0x11223344u, dstData[y * 4 + x]);
			}
		}
	}

	TEST(Lanczos3_SinglePixelProducesConstantOutput)
	{
		uint32_t srcData[] = { 0x11223344 };
		uint32_t dstData[16] = {};
		FilterBuffer src, dst;
		src.Construct(SizeInt(1, 1), 4, reinterpret_cast<uint8_t*>(srcData), 4);
		dst.Construct(SizeInt(4, 4), 4, reinterpret_cast<uint8_t*>(dstData), 16);
		Scale::AutoFilter(Mode::Lanczos3, src, dst, RectInt(PointInt(0, 0), SizeInt(2, 2)), Img::Format::ARGB8888, 2.0f);
		for (int y = 0; y < 2; ++y) {
			for (int x = 0; x < 2; ++x) {
				CHECK_EQUAL(0x11223344u, dstData[y * 4 + x]);
			}
		}
	}

	TEST(NearestNeighbor_RepeatsAndConvertsPixels)
	{
		uint32_t src[] = { 0x11223344, 0x55667788, 0x99aabbcc, 0xddeeff00 };
		uint32_t dst[16] = {};
		FilterBuffer srcFb, dstFb;
		srcFb.Construct(SizeInt(2, 2), 4, reinterpret_cast<uint8_t*>(src), 8);
		dstFb.Construct(SizeInt(4, 4), 4, reinterpret_cast<uint8_t*>(dst), 16);
		Scale::AutoFilter(Mode::NearestNeighbor, srcFb, dstFb, RectInt(PointInt(0, 0), SizeInt(4, 4)), Img::Format::ARGB8888, 2.0f);
		for (int y = 0; y < 4; ++y) {
			for (int x = 0; x < 4; ++x) {
				CHECK_EQUAL(src[(y / 2) * 2 + (x / 2)], dst[y * 4 + x]);
			}
		}

		uint16_t src1555[] = { 0xfc00, 0x03e0, 0x001f, 0x8000 };
		uint32_t dst1555[16] = {};
		srcFb.Construct(SizeInt(2, 2), 2, reinterpret_cast<uint8_t*>(src1555), 4);
		dstFb.Construct(SizeInt(4, 4), 4, reinterpret_cast<uint8_t*>(dst1555), 16);
		Scale::AutoFilter(Mode::NearestNeighbor, srcFb, dstFb, RectInt(PointInt(0, 0), SizeInt(4, 4)), Img::Format::ARGB1555, 2.0f);
		CHECK_EQUAL(0xffff0000u, dst1555[0]);
		CHECK_EQUAL(0x0000ff00u, dst1555[2]);
		CHECK_EQUAL(0x000000ffu, dst1555[8]);
		CHECK_EQUAL(0xff000000u, dst1555[10]);
	}
}
