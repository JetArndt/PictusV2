use super::ColorI32;
use core::ptr;

#[repr(C)]
pub struct HlsTriplet {
    pub h: f32,
    pub l: f32,
    pub s: f32,
}

#[inline(always)]
fn color(a: i32, r: i32, g: i32, b: i32) -> ColorI32 {
    ColorI32 { a, r, g, b }
}

#[no_mangle]
pub unsafe extern "C" fn pictus_color_from_dword(dword: u32, out: *mut ColorI32) {
    if out.is_null() {
        return;
    }
    *out = color(
        ((dword >> 24) & 0xff) as i32,
        ((dword >> 16) & 0xff) as i32,
        ((dword >> 8) & 0xff) as i32,
        (dword & 0xff) as i32,
    );
}

#[no_mangle]
pub unsafe extern "C" fn pictus_color_from_inverted_cmyk(
    c: u32,
    m: u32,
    y: u32,
    k: u32,
    out: *mut ColorI32,
) {
    if out.is_null() {
        return;
    }
    *out = color(
        0xff,
        c.wrapping_mul(k).wrapping_div(255) as i32,
        m.wrapping_mul(k).wrapping_div(255) as i32,
        y.wrapping_mul(k).wrapping_div(255) as i32,
    );
}

#[no_mangle]
pub extern "C" fn pictus_color_to_dword(a: i32, r: i32, g: i32, b: i32) -> u32 {
    ((a as u32) << 24)
        .wrapping_add((r as u32) << 16)
        .wrapping_add((g as u32) << 8)
        .wrapping_add(b as u32)
}

#[no_mangle]
pub unsafe extern "C" fn pictus_color_equal(lhs: *const ColorI32, rhs: *const ColorI32) -> i32 {
    if lhs.is_null() || rhs.is_null() {
        return 0;
    }
    let a = ptr::read_unaligned(lhs);
    let b = ptr::read_unaligned(rhs);
    let left = pictus_color_to_dword(a.a, a.r, a.g, a.b);
    let right = pictus_color_to_dword(b.a, b.r, b.g, b.b);
    if left == right { 1 } else { 0 }
}

#[inline(always)]
fn hue_to_rgb(mut m1: f32, m2: f32, mut hue: f32) -> u8 {
    if hue > 360.0f32 {
        hue -= 360.0f32;
    } else if hue < 0.0f32 {
        hue += 360.0f32;
    }

    if hue < 60.0f32 {
        m1 = m1 + (m2 - m1) * hue / 60.0f32;
    } else if hue < 180.0f32 {
        m1 = m2;
    } else if hue < 240.0f32 {
        m1 = m1 + (m2 - m1) * (240.0f32 - hue) / 60.0f32;
    }
    (m1 * 255.0f32) as u8
}

#[no_mangle]
pub extern "C" fn pictus_hue_to_rgb(m1: f32, m2: f32, hue: f32) -> u8 {
    hue_to_rgb(m1, m2, hue)
}

#[no_mangle]
pub unsafe extern "C" fn pictus_rgb_to_hls(r: u8, g: u8, b: u8, out: *mut HlsTriplet) {
    if out.is_null() {
        return;
    }

    let min_val = if r < g {
        if r < b { r } else { b }
    } else if g < b {
        g
    } else {
        b
    };
    let max_val = if r > g {
        if r > b { r } else { b }
    } else if g > b {
        g
    } else {
        b
    };

    let sum = (max_val as i32 + min_val as i32) as f32;
    let mut h = 0.0f32;
    let l = sum / 512.0f32;
    let mut s = 0.0f32;

    if min_val != max_val {
        let diff = (max_val as i32 - min_val as i32) as f32;
        let r_norm = (max_val as i32 - r as i32) as f32 / diff;
        let g_norm = (max_val as i32 - g as i32) as f32 / diff;
        let b_norm = (max_val as i32 - b as i32) as f32 / diff;

        s = if l <= 0.5f32 {
            diff / sum
        } else {
            diff / (512.0f32 - sum)
        };

        if r == max_val {
            h = 60.0f32 * (6.0f32 + b_norm - g_norm);
        } else if g == max_val {
            h = 60.0f32 * (2.0f32 + r_norm - b_norm);
        } else if b == max_val {
            h = 60.0f32 * (4.0f32 + g_norm - r_norm);
        }

        if h > 360.0f32 {
            h -= 360.0f32;
        }
    }

    *out = HlsTriplet { h, l, s };
}

#[no_mangle]
pub unsafe extern "C" fn pictus_hls_to_rgb(
    h: f32,
    l: f32,
    s: f32,
    out: *mut ColorI32,
) {
    if out.is_null() {
        return;
    }

    if s == 0.0f32 {
        let value = (l * 255.0f32) as u8;
        *out = color(0, value as i32, value as i32, value as i32);
        return;
    }

    let m2 = if l <= 0.5f32 {
        l + l * s
    } else {
        l + s - l * s
    };
    let m1 = 2.0f32 * l - m2;

    *out = color(
        0,
        hue_to_rgb(m1, m2, h + 120.0f32) as i32,
        hue_to_rgb(m1, m2, h) as i32,
        hue_to_rgb(m1, m2, h - 120.0f32) as i32,
    );
}
