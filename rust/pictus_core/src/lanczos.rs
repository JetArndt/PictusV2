use super::{
    argb1555_to_argb8888, rgb565_to_argb8888, to_argb, xrgb1555_to_argb8888, ColorI32,
    FORMAT_ARGB1555, FORMAT_ARGB8888, FORMAT_INDEX8, FORMAT_RGB565, FORMAT_XRGB1555,
    FORMAT_XRGB8888,
};
use core::f32::consts::PI;
use core::ptr;

const NUM_SAMPLES: usize = 512;
const KERNEL_SIZE: i32 = 3;

extern "C" {
    fn sinf(value: f32) -> f32;
}

#[derive(Clone, Copy)]
struct ArgbFloat {
    a: f32,
    r: f32,
    g: f32,
    b: f32,
}

impl ArgbFloat {
    const fn zero() -> Self {
        Self {
            a: 0.0,
            r: 0.0,
            g: 0.0,
            b: 0.0,
        }
    }
}

#[derive(Clone, Copy)]
struct Cse {
    center: f32,
    start: i32,
    num: i32,
}

#[inline(always)]
fn clamp_channel(value: f32) -> f32 {
    if value < 0.0 {
        0.0
    } else if value > 255.0 {
        255.0
    } else {
        value
    }
}

#[inline(always)]
fn sinc(x: f32) -> f32 {
    if x == 0.0 {
        1.0
    } else {
        let product = PI * x;
        (unsafe { sinf(product) }) / product
    }
}

#[inline(always)]
fn lanczos3_eval(x: f32) -> f32 {
    let epsilon = f32::EPSILON;
    if x < epsilon && -epsilon < x {
        1.0
    } else {
        sinc(x) * sinc(x / 3.0)
    }
}

fn build_kernel() -> [f32; NUM_SAMPLES + 1] {
    let mut kernel = [0.0f32; NUM_SAMPLES + 1];
    let mut i = 0usize;
    while i < NUM_SAMPLES {
        let val = 3.0f32 * (i as i32 - (NUM_SAMPLES / 2) as i32) as f32
            / ((NUM_SAMPLES as f32) * 0.5f32);
        kernel[i] = lanczos3_eval(val);
        i += 1;
    }
    // The C++ table only stored samples [0, 512). The support boundary at
    // index 512 is evaluated explicitly as zero instead of reading past it.
    kernel[NUM_SAMPLES] = lanczos3_eval(3.0f32);
    kernel
}

#[inline(always)]
fn determine_cse(i: i32, max: i32, support: f32, zoom: f32) -> Cse {
    let center = (i as f32 + 0.5f32) / zoom;
    let mut start = (center - support + 0.5f32) as i32;
    if start < 0 {
        start = 0;
    }
    let mut end = (center + support + 0.5f32) as i32;
    if end > max {
        end = max;
    }
    if start > end {
        start = end;
    }
    Cse {
        center,
        start,
        num: end - start,
    }
}

#[inline(always)]
fn contribution(
    kernel: &[f32; NUM_SAMPLES + 1],
    cse: &Cse,
    index: i32,
    scale_factor: f32,
) -> f32 {
    let sx = 0.5f32 + cse.start as f32 - cse.center + index as f32;
    let sample = (NUM_SAMPLES / 2) as i32 + (sx * scale_factor) as i32;
    if sample < 0 {
        kernel[0]
    } else if sample > NUM_SAMPLES as i32 {
        kernel[NUM_SAMPLES]
    } else {
        kernel[sample as usize]
    }
}

unsafe fn convert_pixel(
    format: i32,
    source_row: *const u8,
    pixel_index: usize,
    palette: *const ColorI32,
) -> ArgbFloat {
    if format == FORMAT_ARGB8888 || format == FORMAT_XRGB8888 {
        let value = ptr::read_unaligned(source_row.add(pixel_index * 4) as *const u32);
        let alpha = if format == FORMAT_ARGB8888 {
            ((value >> 24) & 0xff) as f32
        } else {
            255.0f32
        };
        return ArgbFloat {
            a: alpha,
            r: ((value >> 16) & 0xff) as f32,
            g: ((value >> 8) & 0xff) as f32,
            b: (value & 0xff) as f32,
        };
    }

    if format == FORMAT_ARGB1555
        || format == FORMAT_XRGB1555
        || format == FORMAT_RGB565
    {
        let packed = ptr::read_unaligned(source_row.add(pixel_index * 2) as *const u16);
        let converted = if format == FORMAT_ARGB1555 {
            argb1555_to_argb8888(packed)
        } else if format == FORMAT_XRGB1555 {
            xrgb1555_to_argb8888(packed)
        } else {
            rgb565_to_argb8888(packed)
        };
        return ArgbFloat {
            a: ((converted >> 24) & 0xff) as f32,
            r: ((converted >> 16) & 0xff) as f32,
            g: ((converted >> 8) & 0xff) as f32,
            b: (converted & 0xff) as f32,
        };
    }

    let index = *source_row.add(pixel_index);
    let color = ptr::read_unaligned(palette.add(index as usize));
    ArgbFloat {
        a: color.a as f32,
        r: color.r as f32,
        g: color.g as f32,
        b: color.b as f32,
    }
}

#[inline(always)]
fn normalize_pixel(format: i32, value: &mut ArgbFloat, multiplier: f32) {
    if format == FORMAT_XRGB8888 || format == FORMAT_XRGB1555 || format == FORMAT_RGB565 {
        value.r = clamp_channel(value.r * multiplier);
        value.g = clamp_channel(value.g * multiplier);
        value.b = clamp_channel(value.b * multiplier);
    } else {
        value.a = clamp_channel(value.a * multiplier);
        value.r = clamp_channel(value.r * multiplier);
        value.g = clamp_channel(value.g * multiplier);
        value.b = clamp_channel(value.b * multiplier);
    }
}

unsafe fn process_pixel(
    kernel: &[f32; NUM_SAMPLES + 1],
    source: *const u8,
    source_stride: usize,
    format: i32,
    palette: *const ColorI32,
    cse_x: &Cse,
    cse_y: &Cse,
    scale_factor: f32,
) -> u32 {
    let mut dest = ArgbFloat::zero();
    let mut density = 0.0f32;

    let mut ny = 0i32;
    while ny < cse_y.num {
        let ycontrib = contribution(kernel, cse_y, ny, scale_factor);
        let row = source.add((cse_y.start + ny) as usize * source_stride);
        let mut nx = 0i32;
        while nx < cse_x.num {
            let xcontrib = contribution(kernel, cse_x, nx, scale_factor);
            let combined = xcontrib * ycontrib;
            density += combined;
            let pixel = convert_pixel(format, row, (cse_x.start + nx) as usize, palette);
            dest.a += pixel.a * combined;
            dest.r += pixel.r * combined;
            dest.g += pixel.g * combined;
            dest.b += pixel.b * combined;
            nx += 1;
        }
        ny += 1;
    }

    if density != 0.0f32 && density != 1.0f32 {
        normalize_pixel(format, &mut dest, 1.0f32 / density);
    }

    let a = dest.a as i32 as u32;
    let r = dest.r as i32 as u32;
    let g = dest.g as i32 as u32;
    let b = dest.b as i32 as u32;
    to_argb(a, r, g, b)
}

#[no_mangle]
pub unsafe extern "C" fn pictus_lanczos3(
    source: *const u8,
    source_stride: usize,
    source_width: i32,
    source_height: i32,
    dest: *mut u8,
    dest_stride: usize,
    region_left: i32,
    region_top: i32,
    width: i32,
    height: i32,
    format: i32,
    palette: *const ColorI32,
    zoom: f32,
) {
    if source.is_null()
        || dest.is_null()
        || source_width <= 0
        || source_height <= 0
        || width <= 0
        || height <= 0
        || zoom <= 0.0f32
        || format < FORMAT_ARGB8888
        || format > FORMAT_INDEX8
        || (format == FORMAT_INDEX8 && palette.is_null())
    {
        return;
    }

    let kernel = build_kernel();
    let scale_factor = ((NUM_SAMPLES as f32 * 0.5f32) / KERNEL_SIZE as f32)
        * if zoom < 1.0f32 { zoom } else { 1.0f32 };

    let mut y = 0i32;
    while y < height {
        let cse_y = determine_cse(region_top + y, source_height, KERNEL_SIZE as f32, zoom);
        let dest_row = dest.add(y as usize * dest_stride) as *mut u32;
        let mut x = 0i32;
        while x < width {
            let cse_x = determine_cse(region_left + x, source_width, KERNEL_SIZE as f32, zoom);
            let value = process_pixel(
                &kernel,
                source,
                source_stride,
                format,
                palette,
                &cse_x,
                &cse_y,
                scale_factor,
            );
            ptr::write_unaligned(dest_row.add(x as usize), value);
            x += 1;
        }
        y += 1;
    }
}
