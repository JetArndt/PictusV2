use super::ColorI32;
use core::ptr;

#[inline(always)]
fn color(a: i32, r: i32, g: i32, b: i32) -> ColorI32 {
    ColorI32 { a, r, g, b }
}

#[inline(always)]
fn set_entry(palette: *mut ColorI32, index: i32, value: ColorI32) {
    if index >= 0 && index <= 255 {
        unsafe {
            ptr::write_unaligned(palette.add(index as usize), value);
        }
    }
}

#[no_mangle]
pub unsafe extern "C" fn pictus_grayscale_palette(
    min_entry: i32,
    max_entry: i32,
    out: *mut ColorI32,
) {
    if out.is_null() {
        return;
    }

    let mut i = 0usize;
    while i < 256 {
        ptr::write_unaligned(out.add(i), color(0, 0, 0, 0));
        i += 1;
    }

    let boundary = (max_entry - min_entry).wrapping_abs();
    if min_entry < max_entry {
        let mut entry = 0i32;
        while entry <= boundary {
            let intensity = if boundary == 0 {
                0
            } else {
                (entry.wrapping_mul(255) / boundary) as u8
            };
            set_entry(
                out,
                entry.wrapping_add(min_entry),
                color(0xff, intensity as i32, intensity as i32, intensity as i32),
            );
            entry += 1;
        }
    } else {
        let mut entry = 0i32;
        while entry <= boundary {
            let intensity = if boundary == 0 {
                255
            } else {
                (255 - entry.wrapping_mul(255) / boundary) as u8
            };
            set_entry(
                out,
                entry.wrapping_add(max_entry),
                color(0xff, intensity as i32, intensity as i32, intensity as i32),
            );
            entry += 1;
        }
    }
}

#[no_mangle]
pub unsafe extern "C" fn pictus_palette_equal(
    lhs: *const ColorI32,
    rhs: *const ColorI32,
) -> i32 {
    if lhs.is_null() || rhs.is_null() {
        return 0;
    }

    let mut i = 0usize;
    while i < 256 {
        let left = ptr::read_unaligned(lhs.add(i));
        let right = ptr::read_unaligned(rhs.add(i));
        if super::color::pictus_color_equal(&left, &right) == 0 {
            return 0;
        }
        i += 1;
    }
    1
}
