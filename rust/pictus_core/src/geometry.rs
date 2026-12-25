pub(crate) const ROTATE_DEFAULT: i32 = 0;
pub(crate) const ROTATE_FLIP_X: i32 = 1;
pub(crate) const ROTATE_FLIP_Y: i32 = 2;
pub(crate) const ROTATE_90: i32 = 3;
pub(crate) const ROTATE_90_FLIP_Y: i32 = 4;
pub(crate) const ROTATE_180: i32 = 5;
pub(crate) const ROTATE_270: i32 = 6;
pub(crate) const ROTATE_270_FLIP_Y: i32 = 7;

fn rotate_right(angle: i32) -> i32 {
    match angle {
        ROTATE_DEFAULT => ROTATE_90,
        ROTATE_FLIP_X => ROTATE_90_FLIP_Y,
        ROTATE_FLIP_Y => ROTATE_270_FLIP_Y,
        ROTATE_90 => ROTATE_180,
        ROTATE_90_FLIP_Y => ROTATE_FLIP_Y,
        ROTATE_180 => ROTATE_270,
        ROTATE_270 => ROTATE_DEFAULT,
        ROTATE_270_FLIP_Y => ROTATE_FLIP_X,
        _ => -1,
    }
}

fn rotate_left(angle: i32) -> i32 {
    let first = rotate_right(angle);
    if first < 0 {
        return -1;
    }
    let second = rotate_right(first);
    if second < 0 {
        return -1;
    }
    rotate_right(second)
}

fn mirror(angle: i32) -> i32 {
    match angle {
        ROTATE_DEFAULT => ROTATE_FLIP_X,
        ROTATE_FLIP_X => ROTATE_DEFAULT,
        ROTATE_FLIP_Y => ROTATE_180,
        ROTATE_90 => ROTATE_270_FLIP_Y,
        ROTATE_90_FLIP_Y => ROTATE_270,
        ROTATE_180 => ROTATE_FLIP_Y,
        ROTATE_270 => ROTATE_90_FLIP_Y,
        ROTATE_270_FLIP_Y => ROTATE_90,
        _ => -1,
    }
}

fn flip(angle: i32) -> i32 {
    match angle {
        ROTATE_DEFAULT => ROTATE_FLIP_Y,
        ROTATE_FLIP_X => ROTATE_180,
        ROTATE_FLIP_Y => ROTATE_DEFAULT,
        ROTATE_90 => ROTATE_90_FLIP_Y,
        ROTATE_90_FLIP_Y => ROTATE_90,
        ROTATE_180 => ROTATE_FLIP_X,
        ROTATE_270 => ROTATE_270_FLIP_Y,
        ROTATE_270_FLIP_Y => ROTATE_270,
        _ => -1,
    }
}

#[no_mangle]
pub extern "C" fn pictus_rotate_right(angle: i32) -> i32 {
    rotate_right(angle)
}

#[no_mangle]
pub extern "C" fn pictus_rotate_left(angle: i32) -> i32 {
    rotate_left(angle)
}

#[no_mangle]
pub extern "C" fn pictus_mirror(angle: i32) -> i32 {
    mirror(angle)
}

#[no_mangle]
pub extern "C" fn pictus_flip(angle: i32) -> i32 {
    flip(angle)
}

#[no_mangle]
pub extern "C" fn pictus_final_angle(requested: i32, meta: i32) -> i32 {
    match requested {
        ROTATE_DEFAULT => meta,
        ROTATE_FLIP_X => mirror(meta),
        ROTATE_FLIP_Y => flip(meta),
        ROTATE_90 => rotate_right(meta),
        ROTATE_90_FLIP_Y => {
            let result = rotate_right(meta);
            if result < 0 { -1 } else { flip(result) }
        }
        ROTATE_180 => {
            let first = rotate_right(meta);
            if first < 0 { -1 } else { rotate_right(first) }
        }
        ROTATE_270 => rotate_left(meta),
        ROTATE_270_FLIP_Y => {
            let result = rotate_left(meta);
            if result < 0 { -1 } else { flip(result) }
        }
        _ => -1,
    }
}

#[no_mangle]
pub unsafe extern "C" fn pictus_calculate_unzoomed_size(
    width: i32,
    height: i32,
    angle: i32,
    out_width: *mut i32,
    out_height: *mut i32,
) {
    if out_width.is_null() || out_height.is_null() {
        return;
    }

    if angle == ROTATE_90
        || angle == ROTATE_90_FLIP_Y
        || angle == ROTATE_270
        || angle == ROTATE_270_FLIP_Y
    {
        *out_width = height;
        *out_height = width;
    } else {
        *out_width = width;
        *out_height = height;
    }
}

#[no_mangle]
pub extern "C" fn pictus_estimate_pixel_size(format: i32) -> u8 {
    match format {
        1 | 2 => 4,
        3 | 4 | 5 => 2,
        6 => 1,
        _ => 0,
    }
}

#[no_mangle]
pub extern "C" fn pictus_has_alpha(format: i32) -> i32 {
    match format {
        1 | 3 | 6 => 1,
        _ => 0,
    }
}

fn rotate_rect_impl(
    left: i32,
    top: i32,
    width: i32,
    height: i32,
    boundary_width: i32,
    boundary_height: i32,
    angle: i32,
) -> Option<(i32, i32, i32, i32)> {
    match angle {
        ROTATE_DEFAULT => Some((left, top, width, height)),
        ROTATE_FLIP_X => Some((
            boundary_width - left - width,
            top,
            width,
            height,
        )),
        ROTATE_FLIP_Y => Some((
            left,
            boundary_height - top - height,
            width,
            height,
        )),
        ROTATE_90 => Some((
            top,
            boundary_width - (left + width),
            height,
            width,
        )),
        ROTATE_180 => {
            let (l, t, w, h) = rotate_rect_impl(
                left,
                top,
                width,
                height,
                boundary_width,
                boundary_height,
                ROTATE_FLIP_Y,
            )?;
            rotate_rect_impl(
                l,
                t,
                w,
                h,
                boundary_width,
                boundary_height,
                ROTATE_FLIP_X,
            )
        }
        ROTATE_270 => {
            let (l, t, w, h) = rotate_rect_impl(
                left,
                top,
                width,
                height,
                boundary_width,
                boundary_height,
                ROTATE_FLIP_Y,
            )?;
            let (l, t, w, h) = rotate_rect_impl(
                l,
                t,
                w,
                h,
                boundary_width,
                boundary_height,
                ROTATE_FLIP_X,
            )?;
            rotate_rect_impl(
                l,
                t,
                w,
                h,
                boundary_width,
                boundary_height,
                ROTATE_90,
            )
        }
        _ => None,
    }
}

#[no_mangle]
pub unsafe extern "C" fn pictus_rotate_rect(
    left: i32,
    top: i32,
    width: i32,
    height: i32,
    boundary_width: i32,
    boundary_height: i32,
    angle: i32,
    out_left: *mut i32,
    out_top: *mut i32,
    out_width: *mut i32,
    out_height: *mut i32,
) -> i32 {
    let result = rotate_rect_impl(
        left,
        top,
        width,
        height,
        boundary_width,
        boundary_height,
        angle,
    );
    match result {
        Some((l, t, w, h)) => {
            if !out_left.is_null() {
                *out_left = l;
            }
            if !out_top.is_null() {
                *out_top = t;
            }
            if !out_width.is_null() {
                *out_width = w;
            }
            if !out_height.is_null() {
                *out_height = h;
            }
            1
        }
        None => 0,
    }
}

#[no_mangle]
pub unsafe extern "C" fn pictus_clip_region_to_buffers(
    source_left: i32,
    source_top: i32,
    source_right: i32,
    source_bottom: i32,
    dest_x: i32,
    dest_y: i32,
    source_width: i32,
    source_height: i32,
    dest_width: i32,
    dest_height: i32,
    out_left: *mut i32,
    out_top: *mut i32,
    out_right: *mut i32,
    out_bottom: *mut i32,
) {
    if out_left.is_null()
        || out_top.is_null()
        || out_right.is_null()
        || out_bottom.is_null()
    {
        return;
    }

    let mut y1 = if source_top > 0 { source_top } else { 0 };
    let mut y2 = if source_bottom < source_height {
        source_bottom
    } else {
        source_height
    };
    let mut x1 = if source_left > 0 { source_left } else { 0 };
    let mut x2 = if source_right < source_width {
        source_right
    } else {
        source_width
    };

    if dest_x < 0 && x1 < -dest_x {
        x1 = -dest_x;
    }
    if dest_y < 0 && y1 < -dest_y {
        y1 = -dest_y;
    }
    if x2.wrapping_add(dest_x) > dest_width {
        x2 = dest_width.wrapping_sub(dest_x);
    }
    if y2.wrapping_add(dest_y) > dest_height {
        y2 = dest_height.wrapping_sub(dest_y);
    }

    if x2 <= x1 || y2 <= y1 {
        *out_left = x1;
        *out_top = y1;
        *out_right = x1;
        *out_bottom = y1;
    } else {
        *out_left = x1;
        *out_top = y1;
        *out_right = x2;
        *out_bottom = y2;
    }
}

fn crop_value(value: i32, zoom: f32, cap: i32) -> i32 {
    let scaled = 0.5f32 + value as f32 / zoom;
    if scaled as i32 > cap {
        (0.5f32 + cap as f32 * zoom) as i32
    } else {
        value
    }
}

#[no_mangle]
pub unsafe extern "C" fn pictus_crop_resample_regions(
    region_left: i32,
    region_top: i32,
    region_right: i32,
    region_bottom: i32,
    source_width: i32,
    source_height: i32,
    dest_width: i32,
    dest_height: i32,
    zoom: f32,
    out_left: *mut i32,
    out_top: *mut i32,
    out_right: *mut i32,
    out_bottom: *mut i32,
) {
    if out_left.is_null()
        || out_top.is_null()
        || out_right.is_null()
        || out_bottom.is_null()
    {
        return;
    }

    let x1 = if region_left > 0 { region_left } else { 0 };
    let x2_cap = dest_width.wrapping_add(x1);
    let x2 = if region_right < x2_cap {
        region_right
    } else {
        x2_cap
    };
    let y1 = if region_top > 0 { region_top } else { 0 };
    let y2_cap = dest_height.wrapping_add(y1);
    let y2 = if region_bottom < y2_cap {
        region_bottom
    } else {
        y2_cap
    };

    let x1 = crop_value(x1, zoom, source_width);
    let x2 = crop_value(x2, zoom, source_width);
    let y1 = crop_value(y1, zoom, source_height);
    let y2 = crop_value(y2, zoom, source_height);

    *out_left = x1;
    *out_top = y1;
    *out_right = x2;
    *out_bottom = y2;
}

#[no_mangle]
pub unsafe extern "C" fn pictus_validate_buffers(
    source: *const u8,
    dest: *const u8,
) -> i32 {
    if source.is_null() || dest.is_null() {
        0
    } else {
        1
    }
}
