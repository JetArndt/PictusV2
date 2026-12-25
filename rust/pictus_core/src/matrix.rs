use core::ptr;

extern "C" {
    fn sinf(value: f32) -> f32;
    fn cosf(value: f32) -> f32;
}

unsafe fn clear(out: *mut f32) {
    let mut i = 0usize;
    while i < 16 {
        ptr::write(out.add(i), 0.0f32);
        i += 1;
    }
}

#[no_mangle]
pub unsafe extern "C" fn pictus_matrix_identity(out: *mut f32) {
    if out.is_null() {
        return;
    }
    clear(out);
    *out.add(0) = 1.0f32;
    *out.add(5) = 1.0f32;
    *out.add(10) = 1.0f32;
    *out.add(15) = 1.0f32;
}

#[no_mangle]
pub unsafe extern "C" fn pictus_matrix_orthographic(
    left: f32,
    top: f32,
    right: f32,
    bottom: f32,
    out: *mut f32,
) {
    if out.is_null() {
        return;
    }
    clear(out);

    *out.add(0) = 2.0f32 / (right - left);
    *out.add(5) = 2.0f32 / (top - bottom);
    *out.add(10) = 1.0f32;
    *out.add(12) = (left + right) / (left - right);
    *out.add(13) = (top + bottom) / (bottom - top);
    *out.add(14) = 0.0f32;
    *out.add(15) = 1.0f32;
}

#[no_mangle]
pub unsafe extern "C" fn pictus_matrix_rotate(angle: f32, out: *mut f32) {
    if out.is_null() {
        return;
    }
    let cos_t = cosf(angle);
    let sin_t = sinf(angle);

    clear(out);
    *out.add(0) = cos_t;
    *out.add(1) = -sin_t;
    *out.add(4) = sin_t;
    *out.add(5) = cos_t;
    *out.add(10) = 1.0f32;
    *out.add(15) = 1.0f32;
}

#[no_mangle]
pub unsafe extern "C" fn pictus_matrix_scale(x: f32, y: f32, z: f32, out: *mut f32) {
    if out.is_null() {
        return;
    }
    clear(out);
    *out.add(0) = x;
    *out.add(5) = y;
    *out.add(10) = z;
    *out.add(15) = 1.0f32;
}

#[no_mangle]
pub unsafe extern "C" fn pictus_matrix_translate(x: f32, y: f32, z: f32, out: *mut f32) {
    if out.is_null() {
        return;
    }
    clear(out);
    *out.add(0) = 1.0f32;
    *out.add(5) = 1.0f32;
    *out.add(10) = 1.0f32;
    *out.add(12) = x;
    *out.add(13) = y;
    *out.add(14) = z;
    *out.add(15) = 1.0f32;
}

#[no_mangle]
pub unsafe extern "C" fn pictus_matrix_multiply(
    lhs: *const f32,
    rhs: *const f32,
    out: *mut f32,
) {
    if lhs.is_null() || rhs.is_null() || out.is_null() {
        return;
    }

    let mut result = [0.0f32; 16];
    let mut y = 0usize;
    while y < 4 {
        let mut x = 0usize;
        while x < 4 {
            result[y * 4 + x] = *lhs.add(y * 4)
                * *rhs.add(x)
                + *lhs.add(y * 4 + 1) * *rhs.add(4 + x)
                + *lhs.add(y * 4 + 2) * *rhs.add(8 + x)
                + *lhs.add(y * 4 + 3) * *rhs.add(12 + x);
            x += 1;
        }
        y += 1;
    }

    let mut i = 0usize;
    while i < 16 {
        *out.add(i) = result[i];
        i += 1;
    }
}
