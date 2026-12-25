#ifndef ILLA_FILTER_RUST_H
#define ILLA_FILTER_RUST_H

#include <cstddef>
#include <cstdint>

extern "C" {
	void pictus_brightness_contrast(
		const uint8_t* source,
		size_t sourceStride,
		uint8_t* dest,
		size_t destStride,
		int32_t x1,
		int32_t y1,
		int32_t x2,
		int32_t y2,
		int32_t destX,
		int32_t destY,
		int32_t brightness,
		int32_t contrast);

	void pictus_gamma(
		const uint8_t* source,
		size_t sourceStride,
		uint8_t* dest,
		size_t destStride,
		int32_t x1,
		int32_t y1,
		int32_t x2,
		int32_t y2,
		int32_t destX,
		int32_t destY,
		const uint8_t* gammaTable);

	void pictus_solid_color(
		const uint8_t* source,
		size_t sourceStride,
		uint8_t* dest,
		size_t destStride,
		int32_t x1,
		int32_t y1,
		int32_t x2,
		int32_t y2,
		int32_t destX,
		int32_t destY,
		uint32_t bgrDword);

	void pictus_crossblend(
		const uint8_t* a,
		size_t aStride,
		const uint8_t* b,
		size_t bStride,
		uint8_t* dest,
		size_t destStride,
		int32_t topLeftAX,
		int32_t topLeftAY,
		int32_t topLeftBX,
		int32_t topLeftBY,
		int32_t destX,
		int32_t destY,
		int32_t width,
		int32_t height);

	void pictus_premultiply_alpha(
		uint8_t* buffer,
		size_t stride,
		int32_t width,
		int32_t height);

	void pictus_set_alpha(
		uint8_t* buffer,
		size_t stride,
		int32_t width,
		int32_t height,
		int32_t alpha);

	void pictus_indexed_color_key(
		const uint8_t* source,
		size_t sourceStride,
		uint8_t* dest,
		size_t destStride,
		int32_t x1,
		int32_t y1,
		int32_t x2,
		int32_t y2,
		int32_t destX,
		int32_t destY,
		const void* palette,
		uint8_t colorKey);

	void pictus_direct_copy(
		const uint8_t* source,
		size_t sourceStride,
		uint8_t* dest,
		size_t destStride,
		int32_t left,
		int32_t top,
		int32_t width,
		int32_t height,
		int32_t format,
		const void* palette);

	void pictus_nearest_neighbor(
		const uint8_t* source,
		size_t sourceStride,
		uint8_t* dest,
		size_t destStride,
		int32_t left,
		int32_t top,
		int32_t width,
		int32_t height,
		int32_t format,
		const void* palette,
		float zoom);

	void pictus_bilinear(
		const uint8_t* source,
		size_t sourceStride,
		int32_t sourceWidth,
		int32_t sourceHeight,
		uint8_t* dest,
		size_t destStride,
		int32_t left,
		int32_t top,
		int32_t width,
		int32_t height,
		int32_t format,
		const void* palette,
		float zoom);

	void pictus_rotate_fixed(
		const uint8_t* source,
		size_t sourceStride,
		uint8_t* dest,
		size_t destStride,
		int32_t regionLeft,
		int32_t regionTop,
		int32_t regionWidth,
		int32_t regionHeight,
		int32_t destX,
		int32_t destY,
		int32_t angle);
}

#endif
