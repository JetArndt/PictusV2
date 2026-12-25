#ifndef ILLA_RUST_ILLA_H
#define ILLA_RUST_ILLA_H

#include <cstddef>
#include <cstdint>

struct PictusColorI32 {
	int32_t a;
	int32_t r;
	int32_t g;
	int32_t b;
};

struct PictusHlsTriplet {
	float h;
	float l;
	float s;
};

extern "C" {
	void pictus_color_from_dword(uint32_t dword, PictusColorI32* out);
	void pictus_color_from_inverted_cmyk(uint32_t c, uint32_t m, uint32_t y, uint32_t k, PictusColorI32* out);
	uint32_t pictus_color_to_dword(int32_t a, int32_t r, int32_t g, int32_t b);
	int32_t pictus_color_equal(const PictusColorI32* lhs, const PictusColorI32* rhs);
	void pictus_rgb_to_hls(uint8_t r, uint8_t g, uint8_t b, PictusHlsTriplet* out);
	uint8_t pictus_hue_to_rgb(float m1, float m2, float hue);
	void pictus_hls_to_rgb(float h, float l, float s, PictusColorI32* out);

	void pictus_grayscale_palette(int32_t min_entry, int32_t max_entry, PictusColorI32* out);
	int32_t pictus_palette_equal(const PictusColorI32* lhs, const PictusColorI32* rhs);

	int32_t pictus_rotate_right(int32_t angle);
	int32_t pictus_rotate_left(int32_t angle);
	int32_t pictus_mirror(int32_t angle);
	int32_t pictus_flip(int32_t angle);
	int32_t pictus_final_angle(int32_t requested, int32_t meta);
	void pictus_calculate_unzoomed_size(int32_t width, int32_t height, int32_t angle, int32_t* out_width, int32_t* out_height);
	uint8_t pictus_estimate_pixel_size(int32_t format);
	int32_t pictus_has_alpha(int32_t format);

	int32_t pictus_rotate_rect(
		int32_t left,
		int32_t top,
		int32_t width,
		int32_t height,
		int32_t boundary_width,
		int32_t boundary_height,
		int32_t angle,
		int32_t* out_left,
		int32_t* out_top,
		int32_t* out_width,
		int32_t* out_height);

	int32_t pictus_clip_region_to_buffers(
		int32_t source_left,
		int32_t source_top,
		int32_t source_right,
		int32_t source_bottom,
		int32_t dest_x,
		int32_t dest_y,
		int32_t source_width,
		int32_t source_height,
		int32_t dest_width,
		int32_t dest_height,
		int32_t* out_left,
		int32_t* out_top,
		int32_t* out_right,
		int32_t* out_bottom);

	void pictus_crop_resample_regions(
		int32_t region_left,
		int32_t region_top,
		int32_t region_right,
		int32_t region_bottom,
		int32_t source_width,
		int32_t source_height,
		int32_t dest_width,
		int32_t dest_height,
		float zoom,
		int32_t* out_left,
		int32_t* out_top,
		int32_t* out_right,
		int32_t* out_bottom);

	int32_t pictus_validate_buffers(const uint8_t* source, const uint8_t* dest);

	void pictus_lanczos3(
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
		const PictusColorI32* palette,
		float zoom);
}

#endif
