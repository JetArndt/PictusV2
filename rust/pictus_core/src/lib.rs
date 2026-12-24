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

#[repr(C)]
struct ColorI32 {
    a: i32,
    r: i32,
    g: i32,
    b: i32,
}

const FORMAT_ARGB8888: i32 = 1;
const FORMAT_XRGB8888: i32 = 2;
const FORMAT_ARGB1555: i32 = 3;
const FORMAT_XRGB1555: i32 = 4;
const FORMAT_RGB565: i32 = 5;
const FORMAT_INDEX8: i32 = 6;

#[inline(always)]
fn channel5_to_8(value: u32) -> u32 {
    (value << 3) | (value >> 2)
}

#[inline(always)]
fn channel6_to_8(value: u32) -> u32 {
    (value << 2) | (value >> 4)
}

#[inline(always)]
fn argb1555_to_argb8888(src: u16) -> u32 {
    let value = src as u32;
    let alpha = ((value >> 15) & 1) * 255;
    let red = channel5_to_8((value >> 10) & 0x1f);
    let green = channel5_to_8((value >> 5) & 0x1f);
    let blue = channel5_to_8(value & 0x1f);
    to_argb(alpha, red, green, blue)
}

#[inline(always)]
fn xrgb1555_to_argb8888(src: u16) -> u32 {
    let value = src as u32;
    let red = channel5_to_8((value >> 10) & 0x1f);
    let green = channel5_to_8((value >> 5) & 0x1f);
    let blue = channel5_to_8(value & 0x1f);
    to_argb(255, red, green, blue)
}

#[inline(always)]
fn rgb565_to_argb8888(src: u16) -> u32 {
    let value = src as u32;
    let red = channel5_to_8((value >> 11) & 0x1f);
    let green = channel6_to_8((value >> 5) & 0x3f);
    let blue = channel5_to_8(value & 0x1f);
    to_argb(255, red, green, blue)
}

#[inline(always)]
unsafe fn palette_color(palette: *const ColorI32, index: u8) -> u32 {
    let color = ptr::read_unaligned(palette.add(index as usize));
    to_argb(color.a as u32, color.r as u32, color.g as u32, color.b as u32)
}

#[inline(always)]
fn is_supported_scale_format(format: i32) -> bool {
    format >= FORMAT_ARGB8888 && format <= FORMAT_INDEX8
}

#[no_mangle]
pub unsafe extern "C" fn pictus_direct_copy(
    source: *const u8,
    source_stride: usize,
    dest: *mut u8,
    dest_stride: usize,
    left: i32,
    top: i32,
    width: i32,
    height: i32,
    format: i32,
    palette: *const ColorI32,
) {
    if source.is_null()
        || dest.is_null()
        || width <= 0
        || height <= 0
        || !is_supported_scale_format(format)
        || (format == FORMAT_INDEX8 && palette.is_null())
    {
        return;
    }

    if format == FORMAT_ARGB8888 || format == FORMAT_XRGB8888 {
        let row_bytes = (width as usize) * 4;
        let source_offset =
            (top as isize) * (source_stride as isize) + (left as isize) * 4;
        let mut source_row = source.wrapping_offset(source_offset);
        let mut dest_row = dest;
        let mut y = 0;
        while y < height {
            ptr::copy_nonoverlapping(source_row, dest_row, row_bytes);
            source_row = source_row.add(source_stride);
            dest_row = dest_row.add(dest_stride);
            y += 1;
        }
        return;
    }

    if format == FORMAT_ARGB1555 || format == FORMAT_XRGB1555 || format == FORMAT_RGB565 {
        let source_stride_pixels = source_stride / 2;
        let dest_stride_pixels = dest_stride / 4;
        let mut source_index =
            (top as isize) * (source_stride_pixels as isize) + (left as isize);
        let mut dest_index: isize = 0;
        let mut y = 0;
        while y < height {
            let mut x = 0;
            while x < width {
                let value = ptr::read_unaligned((source as *const u16).offset(source_index));
                let converted = if format == FORMAT_ARGB1555 {
                    argb1555_to_argb8888(value)
                } else if format == FORMAT_XRGB1555 {
                    xrgb1555_to_argb8888(value)
                } else {
                    rgb565_to_argb8888(value)
                };
                ptr::write_unaligned((dest as *mut u32).offset(dest_index), converted);
                source_index += 1;
                dest_index += 1;
                x += 1;
            }
            source_index += source_stride_pixels as isize - width as isize;
            dest_index += dest_stride_pixels as isize - width as isize;
            y += 1;
        }
        return;
    }

    let dest_stride_pixels = dest_stride / 4;
    let mut source_index =
        (top as isize) * (source_stride as isize) + (left as isize);
    let mut dest_index: isize = 0;
    let mut y = 0;
    while y < height {
        let mut x = 0;
        while x < width {
            let index = *source.offset(source_index);
            ptr::write_unaligned(
                (dest as *mut u32).offset(dest_index),
                palette_color(palette, index),
            );
            source_index += 1;
            dest_index += 1;
            x += 1;
        }
        source_index += source_stride as isize - width as isize;
        dest_index += dest_stride_pixels as isize - width as isize;
        y += 1;
    }
}

#[no_mangle]
pub unsafe extern "C" fn pictus_nearest_neighbor(
    source: *const u8,
    source_stride: usize,
    dest: *mut u8,
    dest_stride: usize,
    left: i32,
    top: i32,
    width: i32,
    height: i32,
    format: i32,
    palette: *const ColorI32,
    zoom: f32,
) {
    if source.is_null()
        || dest.is_null()
        || width <= 0
        || height <= 0
        || zoom <= 0.0
        || !is_supported_scale_format(format)
        || (format == FORMAT_INDEX8 && palette.is_null())
    {
        return;
    }

    let (mul, shift) = if zoom > 10.0 {
        (262144.0f32, 18u32)
    } else {
        (2048.0f32, 11u32)
    };
    let x_step = (mul / zoom) as i32;
    let x_start = x_step.wrapping_mul(left);

    let mut dest_row = dest;
    let mut y = 0;
    while y < height {
        let source_y = (((top + y) as f32) / zoom) as usize;
        let source_row = source.wrapping_add(source_y.wrapping_mul(source_stride));
        let mut dest_pixel = dest_row as *mut u32;
        let mut source_offset = x_start as usize;

        let mut x = 0;
        while x < width {
            let source_index = (source_offset >> shift) as usize;
            let converted = if format == FORMAT_ARGB8888 || format == FORMAT_XRGB8888 {
                ptr::read_unaligned(source_row.add(source_index * 4) as *const u32)
            } else if format == FORMAT_ARGB1555 {
                argb1555_to_argb8888(ptr::read_unaligned(
                    source_row.add(source_index * 2) as *const u16,
                ))
            } else if format == FORMAT_XRGB1555 {
                xrgb1555_to_argb8888(ptr::read_unaligned(
                    source_row.add(source_index * 2) as *const u16,
                ))
            } else if format == FORMAT_RGB565 {
                rgb565_to_argb8888(ptr::read_unaligned(
                    source_row.add(source_index * 2) as *const u16,
                ))
            } else {
                palette_color(palette, *source_row.add(source_index))
            };

            ptr::write_unaligned(dest_pixel, converted);
            dest_pixel = dest_pixel.add(1);
            source_offset = source_offset.wrapping_add(x_step as usize);
            x += 1;
        }

        dest_row = dest_row.add(dest_stride);
        y += 1;
    }
}

#[no_mangle]
pub unsafe extern "C" fn pictus_crossblend(
    a: *const u8,
    a_stride: usize,
    b: *const u8,
    b_stride: usize,
    dest: *mut u8,
    dest_stride: usize,
    top_left_a_x: i32,
    top_left_a_y: i32,
    top_left_b_x: i32,
    top_left_b_y: i32,
    dest_x: i32,
    dest_y: i32,
    width: i32,
    height: i32,
) {
    if a.is_null() || b.is_null() || dest.is_null() {
        return;
    }

    let mut y = 0;
    while y < height {
        let row_a_offset = ((y + top_left_a_y) as isize) * (a_stride as isize) + (top_left_a_x as isize) * 4;
        let row_b_offset = ((y + top_left_b_y) as isize) * (b_stride as isize) + (top_left_b_x as isize) * 4;
        let row_d_offset = ((y + dest_y) as isize) * (dest_stride as isize) + (dest_x as isize) * 4;

        let mut pixel_a = a.wrapping_offset(row_a_offset) as *const u32;
        let mut pixel_b = b.wrapping_offset(row_b_offset) as *const u32;
        let mut pixel_d = dest.wrapping_offset(row_d_offset) as *mut u32;

        let mut x = 0;
        while x < width {
            let pa = ptr::read_unaligned(pixel_a);
            let pb = ptr::read_unaligned(pixel_b);
            let sa = (pa >> 24) & 0xff;
            ptr::write_unaligned(pixel_d, mix_argb8888(pb, pa, sa));

            pixel_a = pixel_a.add(1);
            pixel_b = pixel_b.add(1);
            pixel_d = pixel_d.add(1);
            x += 1;
        }

        y += 1;
    }
}

#[no_mangle]
pub unsafe extern "C" fn pictus_premultiply_alpha(
    buffer: *mut u8,
    stride: usize,
    width: i32,
    height: i32,
) {
    if buffer.is_null() {
        return;
    }

    let mut row = buffer;
    let mut y = 0;
    while y < height {
        let mut pixel = row as *mut u32;
        let mut x = 0;
        while x < width {
            let sp = ptr::read_unaligned(pixel);
            let sa = (sp >> 24) & 0xff;
            let red = (((sp >> 16) & 0xff) * sa) / 0xff;
            let green = (((sp >> 8) & 0xff) * sa) / 0xff;
            let blue = ((sp & 0xff) * sa) / 0xff;
            ptr::write_unaligned(pixel, to_argb(sa, red, green, blue));

            pixel = pixel.add(1);
            x += 1;
        }
        row = row.add(stride);
        y += 1;
    }
}

#[no_mangle]
pub unsafe extern "C" fn pictus_set_alpha(
    buffer: *mut u8,
    stride: usize,
    width: i32,
    height: i32,
    alpha: i32,
) {
    if buffer.is_null() {
        return;
    }

    let alpha_component = (alpha as u32) << 24;
    let mut row = buffer;
    let mut y = 0;
    while y < height {
        let mut pixel = row as *mut u32;
        let mut x = 0;
        while x < width {
            let sp = ptr::read_unaligned(pixel);
            ptr::write_unaligned(pixel, (sp & 0x00ffffff).wrapping_add(alpha_component));

            pixel = pixel.add(1);
            x += 1;
        }
        row = row.add(stride);
        y += 1;
    }
}

#[no_mangle]
pub unsafe extern "C" fn pictus_indexed_color_key(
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
    palette: *const ColorI32,
    color_key: u8,
) {
    if source.is_null() || dest.is_null() || palette.is_null() {
        return;
    }

    let mut source_row = source;
    let dest_offset = (dest_x as isize) * 4 + (dest_y as isize) * (dest_stride as isize);
    let mut dest_row = dest.wrapping_offset(dest_offset);

    let mut y = y1;
    while y < y2 {
        let mut src_pixel = source_row;
        let mut dst_pixel = dest_row as *mut u32;

        let mut x = x1;
        while x < x2 {
            let index = *src_pixel;
            if index != color_key {
                let color = ptr::read_unaligned(palette.add(index as usize));
                ptr::write_unaligned(
                    dst_pixel,
                    to_argb(color.a as u32, color.r as u32, color.g as u32, color.b as u32),
                );
            }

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
