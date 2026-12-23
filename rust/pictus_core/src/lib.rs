#![no_std]

use core::panic::PanicInfo;
use core::ptr;

#[panic_handler]
fn panic(_info: &PanicInfo) -> ! {
    loop {}
}

#[inline(always)]
fn to_argb(a: u32, r: u32, g: u32, b: u32) -> u32 {
    ((a & 0xff) << 24) | ((r & 0xff) << 16) | ((g & 0xff) << 8) | (b & 0xff)
}

#[inline(always)]
fn clamp_channel(value: i32) -> u32 {
    if value < 0 {
        0
    } else if value > 255 {
        255
    } else {
        value as u32
    }
}

#[inline(always)]
fn adjust_channel(channel: u32, brightness: i32, contrast_multiplier: f32) -> u32 {
    let value = ((channel as i32 + brightness) - 127) as f32 * contrast_multiplier;
    let rounded = value as i32 + 127;
    clamp_channel(rounded)
}

#[inline(always)]
fn mix_argb8888(pix1: u32, pix2: u32, alpha: u32) -> u32 {
    let ia = alpha + ((alpha & 0x80) >> 7);
    let dstrb = pix1 & 0x00ff00ff;
    let dstag = (pix1 >> 8) & 0x00ff00ff;

    let srcrb = pix2 & 0x00ff00ff;
    let srcag = (pix2 >> 8) & 0x00ff00ff;

    let drb = srcrb.wrapping_sub(dstrb).wrapping_mul(ia) >> 8;
    let dag = srcag.wrapping_sub(dstag).wrapping_mul(ia) >> 8;

    let rb = drb.wrapping_add(dstrb) & 0x00ff00ff;
    let ag = dag.wrapping_add(dstag).wrapping_shl(8) & 0xff00ff00;

    rb | ag
}

#[no_mangle]
pub unsafe extern "C" fn pictus_brightness_contrast(
    source: *const u8,
    source_stride: usize,
    dest: *mut u8,
    dest_stride: usize,
    x1: i32,
    y1: i32,
    x2: i32,
    y2: i32,
    dest_x: i32,
    dest_y: i32,
    brightness: i32,
    contrast: i32,
) {
    if source.is_null() || dest.is_null() {
        return;
    }

    let contrast_multiplier = (contrast as f32) / 10.0f32;
    let mut source_row = source;
    let dest_offset = (dest_x as isize) * 4 + (dest_y as isize) * (dest_stride as isize);
    let mut dest_row = dest.wrapping_offset(dest_offset);

    let mut y = y1;
    while y < y2 {
        let mut src_pixel = source_row as *const u32;
        let mut dst_pixel = dest_row as *mut u32;

        let mut x = x1;
        while x < x2 {
            let scol = ptr::read_unaligned(src_pixel);
            let alpha = (scol >> 24) & 0xff;
            let red = (scol >> 16) & 0xff;
            let green = (scol >> 8) & 0xff;
            let blue = scol & 0xff;

            let new_red = adjust_channel(red, brightness, contrast_multiplier);
            let new_green = adjust_channel(green, brightness, contrast_multiplier);
            let new_blue = adjust_channel(blue, brightness, contrast_multiplier);

            ptr::write_unaligned(dst_pixel, to_argb(alpha, new_red, new_green, new_blue));

            src_pixel = src_pixel.add(1);
            dst_pixel = dst_pixel.add(1);
            x += 1;
        }

        source_row = source_row.add(source_stride);
        dest_row = dest_row.add(dest_stride);
        y += 1;
    }
}

#[no_mangle]
pub unsafe extern "C" fn pictus_gamma(
    source: *const u8,
    source_stride: usize,
    dest: *mut u8,
    dest_stride: usize,
    x1: i32,
    y1: i32,
    x2: i32,
    y2: i32,
    dest_x: i32,
    dest_y: i32,
    gamma_table: *const u8,
) {
    if source.is_null() || dest.is_null() || gamma_table.is_null() {
        return;
    }

    let mut source_row = source;
    let dest_offset = (dest_x as isize) * 4 + (dest_y as isize) * (dest_stride as isize);
    let mut dest_row = dest.wrapping_offset(dest_offset);

    let mut y = y1;
    while y < y2 {
        let mut src_pixel = source_row as *const u32;
        let mut dst_pixel = dest_row as *mut u32;

        let mut x = x1;
        while x < x2 {
            let scol = ptr::read_unaligned(src_pixel);
            let alpha = (scol >> 24) & 0xff;
            let red = *gamma_table.add(((scol >> 16) & 0xff) as usize) as u32;
            let green = *gamma_table.add(((scol >> 8) & 0xff) as usize) as u32;
            let blue = *gamma_table.add((scol & 0xff) as usize) as u32;

            ptr::write_unaligned(dst_pixel, to_argb(alpha, red, green, blue));

            src_pixel = src_pixel.add(1);
            dst_pixel = dst_pixel.add(1);
            x += 1;
        }

        source_row = source_row.add(source_stride);
        dest_row = dest_row.add(dest_stride);
        y += 1;
    }
}

#[no_mangle]
pub unsafe extern "C" fn pictus_solid_color(
    source: *const u8,
    source_stride: usize,
    dest: *mut u8,
    dest_stride: usize,
    x1: i32,
    y1: i32,
    x2: i32,
    y2: i32,
    dest_x: i32,
    dest_y: i32,
    bgr_dword: u32,
) {
    if source.is_null() || dest.is_null() {
        return;
    }

    let mut source_row = source;
    let dest_offset = (dest_x as isize) * 4 + (dest_y as isize) * (dest_stride as isize);
    let mut dest_row = dest.wrapping_offset(dest_offset);

    let mut y = y1;
    while y < y2 {
        let mut src_pixel = source_row as *const u32;
        let mut dst_pixel = dest_row as *mut u32;

        let mut x = x1;
        while x < x2 {
            let sp = ptr::read_unaligned(src_pixel);
            let sa = (sp >> 24) & 0xff;
            ptr::write_unaligned(dst_pixel, mix_argb8888(bgr_dword, sp, sa));

            src_pixel = src_pixel.add(1);
            dst_pixel = dst_pixel.add(1);
            x += 1;
        }

        source_row = source_row.add(source_stride);
        dest_row = dest_row.add(dest_stride);
        y += 1;
    }
}
