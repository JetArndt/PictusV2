#[inline(always)]
unsafe fn bits_to_bytes(dest: *mut u8, source: *const u8, num_bits: u32) {
    if dest.is_null() || (source.is_null() && num_bits > 0) {
        return;
    }

    let whole_bytes = (num_bits >> 3) as usize;
    let extra_bits = (num_bits & 7) as usize;
    let mut src = source;
    let mut dst = dest;

    let mut current = 0usize;
    while current < whole_bytes {
        let mut byte = *src;
        src = src.add(1);
        let mut bit = 0usize;
        while bit < 8 {
            *dst = (byte & 0x80) >> 7;
            dst = dst.add(1);
            byte <<= 1;
            bit += 1;
        }
        current += 1;
    }

    if extra_bits > 0 {
        let mut byte = *src;
        let mut bit = 0usize;
        while bit < extra_bits {
            *dst = (byte & 0x80) >> 7;
            dst = dst.add(1);
            byte <<= 1;
            bit += 1;
        }
    }
}

#[inline(always)]
unsafe fn crumbs_to_bytes(dest: *mut u8, source: *const u8, num_crumbs: u32) {
    if dest.is_null() || (source.is_null() && num_crumbs > 0) {
        return;
    }

    let whole_bytes = (num_crumbs >> 2) as usize;
    let extra_crumbs = (num_crumbs & 3) as usize;
    let mut src = source;
    let mut dst = dest;

    let mut current = 0usize;
    while current < whole_bytes {
        let byte = *src;
        src = src.add(1);
        *dst = (byte & 0xc0) >> 6;
        *dst.add(1) = (byte & 0x30) >> 4;
        *dst.add(2) = (byte & 0x0c) >> 2;
        *dst.add(3) = byte & 0x03;
        dst = dst.add(4);
        current += 1;
    }

    if extra_crumbs > 0 {
        let mut byte = *src;
        let mut crumb = 0usize;
        while crumb < extra_crumbs {
            *dst = (byte & 0xc0) >> 6;
            dst = dst.add(1);
            byte <<= 2;
            crumb += 1;
        }
    }
}

#[inline(always)]
unsafe fn nibbles_to_bytes(dest: *mut u8, source: *const u8, num_nibbles: u32) {
    if dest.is_null() || (source.is_null() && num_nibbles > 0) {
        return;
    }

    let whole_bytes = (num_nibbles >> 1) as usize;
    let extra_nibble = (num_nibbles & 1) as usize;
    let mut src = source;
    let mut dst = dest;

    let mut current = 0usize;
    while current < whole_bytes {
        let byte = *src;
        src = src.add(1);
        *dst = (byte & 0xf0) >> 4;
        *dst.add(1) = byte & 0x0f;
        dst = dst.add(2);
        current += 1;
    }

    if extra_nibble != 0 {
        *dst = (*src & 0xf0) >> 4;
    }
}

#[no_mangle]
pub unsafe extern "C" fn pictus_bits_to_bytes(
    dest: *mut u8,
    source: *const u8,
    num_bits: u32,
) {
    bits_to_bytes(dest, source, num_bits);
}

#[no_mangle]
pub unsafe extern "C" fn pictus_crumbs_to_bytes(
    dest: *mut u8,
    source: *const u8,
    num_crumbs: u32,
) {
    crumbs_to_bytes(dest, source, num_crumbs);
}

#[no_mangle]
pub unsafe extern "C" fn pictus_nibbles_to_bytes(
    dest: *mut u8,
    source: *const u8,
    num_nibbles: u32,
) {
    nibbles_to_bytes(dest, source, num_nibbles);
}

#[inline(always)]
unsafe fn read_msb_word(source: *const u8, src_index: &mut usize, bit_index: &mut usize, depth: u32) -> u8 {
    let mut value = 0u32;
    let mut copied = 0u32;
    while copied < depth {
        let byte = *source.add(*src_index);
        let bit = ((byte >> (7 - *bit_index)) & 1) as u32;
        value = (value << 1) | bit;
        *bit_index += 1;
        if *bit_index == 8 {
            *bit_index = 0;
            *src_index += 1;
        }
        copied += 1;
    }
    value as u8
}

#[no_mangle]
pub unsafe extern "C" fn pictus_convert_to_bytes(
    dest: *mut u8,
    source: *const u8,
    source_bit_depth: u32,
    num_source_words: u32,
) -> i32 {
    if dest.is_null() || source.is_null() || source_bit_depth == 0 || source_bit_depth > 8 {
        return 0;
    }

    match source_bit_depth {
        1 => {
            bits_to_bytes(dest, source, num_source_words);
            1
        }
        2 => {
            crumbs_to_bytes(dest, source, num_source_words);
            1
        }
        4 => {
            nibbles_to_bytes(dest, source, num_source_words);
            1
        }
        _ => {
            let mut src_index = 0usize;
            let mut bit_index = 0usize;
            let mut i = 0u32;
            while i < num_source_words {
                *dest.add(i as usize) = read_msb_word(
                    source,
                    &mut src_index,
                    &mut bit_index,
                    source_bit_depth,
                );
                i += 1;
            }
            1
        }
    }
}

#[inline(always)]
fn shift_value(value: u32, shift: u32) -> u32 {
    if shift >= 32 {
        0
    } else {
        value.wrapping_shl(shift)
    }
}

unsafe fn get_word_impl(
    source: *const u8,
    source_len: usize,
    byte_index: &mut usize,
    bit_pos: &mut usize,
    word_size: u32,
    msb_first: bool,
    out: *mut i32,
) -> bool {
    if source.is_null() || out.is_null() || word_size == 0 || word_size > 32 {
        return false;
    }

    let mut index = *byte_index;
    let mut pos = *bit_pos;
    let mut accumulated = 0u32;
    let mut dst_pos = 0u32;
    let mut copied = 0u32;

    while copied < word_size {
        if index >= source_len {
            return false;
        }

        let front = *source.add(index) as u32;
        let available = 8u32 - pos as u32;
        let remaining = word_size - copied;
        let to_copy = if available < remaining {
            available
        } else {
            remaining
        };
        if to_copy == 0 {
            return false;
        }

        let mask = ((1u32 << to_copy) - 1) << pos as u32;
        if msb_first {
            let shift = 8u32 - (to_copy + pos as u32);
            let part = (front & mask) >> shift;
            accumulated |= shift_value(part, word_size - (to_copy + dst_pos));
        } else {
            let part = (front & mask) >> pos as u32;
            accumulated |= shift_value(part, dst_pos);
        }

        pos += to_copy as usize;
        if pos > 7 {
            pos = 0;
            index += 1;
        }
        dst_pos += to_copy;
        copied += to_copy;
    }

    *byte_index = index;
    *bit_pos = pos;
    *out = ((accumulated & 0xffff) as u16 as i16) as i32;
    true
}

#[no_mangle]
pub unsafe extern "C" fn pictus_stream_get_word(
    source: *const u8,
    source_len: usize,
    byte_index: *mut usize,
    bit_pos: *mut usize,
    word_size: u32,
    msb_first: i32,
    out: *mut i32,
) -> i32 {
    if byte_index.is_null() || bit_pos.is_null() {
        return 0;
    }
    let mut index = *byte_index;
    let mut pos = *bit_pos;
    if get_word_impl(
        source,
        source_len,
        &mut index,
        &mut pos,
        word_size,
        msb_first != 0,
        out,
    ) {
        *byte_index = index;
        *bit_pos = pos;
        1
    } else {
        0
    }
}

#[no_mangle]
pub unsafe extern "C" fn pictus_stream_get_words_as_bytes(
    source: *const u8,
    source_len: usize,
    byte_index: *mut usize,
    bit_pos: *mut usize,
    word_size: u32,
    msb_first: i32,
    dest: *mut u8,
    num: usize,
) -> i32 {
    if byte_index.is_null() || bit_pos.is_null() || dest.is_null() {
        return 0;
    }

    let mut index = *byte_index;
    let mut pos = *bit_pos;
    let mut i = 0usize;
    while i < num {
        let mut word = 0i32;
        if !get_word_impl(
            source,
            source_len,
            &mut index,
            &mut pos,
            word_size,
            msb_first != 0,
            &mut word,
        ) {
            return 0;
        }
        *dest.add(i) = word as u8;
        i += 1;
    }
    *byte_index = index;
    *bit_pos = pos;
    1
}

#[no_mangle]
pub extern "C" fn pictus_stream_is_words_left(
    source_len: usize,
    byte_index: usize,
    bit_pos: usize,
    word_size: u32,
) -> i32 {
    if byte_index > source_len {
        return 0;
    }
    let remaining_bytes = source_len - byte_index;
    let available = remaining_bytes.saturating_mul(8);
    if available < bit_pos {
        return 0;
    }
    let bits_left = available - bit_pos;
    if bits_left >= word_size as usize { 1 } else { 0 }
}
