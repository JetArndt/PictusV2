#ifndef ORZ_RUST_ORZ_H
#define ORZ_RUST_ORZ_H

#include <cstddef>
#include <cstdint>

extern "C" {
	void pictus_bits_to_bytes(uint8_t* dest, const uint8_t* source, uint32_t num_bits);
	void pictus_crumbs_to_bytes(uint8_t* dest, const uint8_t* source, uint32_t num_crumbs);
	void pictus_nibbles_to_bytes(uint8_t* dest, const uint8_t* source, uint32_t num_nibbles);
	int32_t pictus_convert_to_bytes(uint8_t* dest, const uint8_t* source, uint32_t source_bit_depth, uint32_t num_source_words);

	int32_t pictus_stream_get_word(
		const uint8_t* source,
		size_t source_len,
		size_t* byte_index,
		size_t* bit_pos,
		uint32_t word_size,
		int32_t msb_first,
		int32_t* out_word);
	int32_t pictus_stream_get_words_as_bytes(
		const uint8_t* source,
		size_t source_len,
		size_t* byte_index,
		size_t* bit_pos,
		uint32_t word_size,
		int32_t msb_first,
		uint8_t* dest,
		size_t num);
	int32_t pictus_stream_is_words_left(
		size_t source_len,
		size_t byte_index,
		size_t bit_pos,
		uint32_t word_size);

	void pictus_matrix_identity(float* out);
	void pictus_matrix_orthographic(float left, float top, float right, float bottom, float* out);
	void pictus_matrix_rotate(float angle, float* out);
	void pictus_matrix_scale(float x, float y, float z, float* out);
	void pictus_matrix_translate(float x, float y, float z, float* out);
	void pictus_matrix_multiply(const float* lhs, const float* rhs, float* out);
}

#endif
