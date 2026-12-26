/* Copyright 2022 iwatake2222

Licensed under the Apache License, Version 2.0 (the "License");
you may not use this file except in compliance with the License.
You may obtain a copy of the License at

    http://www.apache.org/licenses/LICENSE-2.0

Unless required by applicable law or agreed to in writing, software
distributed under the License is distributed on an "AS IS" BASIS,
WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
See the License for the specific language governing permissions and
limitations under the License.
==============================================================================*/
/*** Include ***/
#include <cstdint>
#include <cstdio>
#define _USE_MATH_DEFINES
#include <cmath>
#include <vector>
#include <stdexcept>

#include "matrix.h"
#include "rotation_matrix.h"

/*** Macro ***/
static constexpr float ALMOST_ONE = 0.9999999f;

/*** Global variable ***/

/*** Function ***/
static float clamp_one(float value)
{
    if (value <= -1.0) return -ALMOST_ONE;
    else if (value >= 1.0) return ALMOST_ONE;
    else return value;
}

Matrix RotationMatrix::RotateX(float rad)
{
    Matrix mat3_rot = Matrix::Identity(3);
    const float c = std::cos(rad);
    const float s = std::sin(rad);
    float* m = mat3_rot.Data();
    m[4] = c;
    m[5] = -s;
    m[7] = s;
    m[8] = c;
    return mat3_rot;
}

Matrix RotationMatrix::RotateY(float rad)
{
    Matrix mat3_rot = Matrix::Identity(3);
    const float c = std::cos(rad);
    const float s = std::sin(rad);
    float* m = mat3_rot.Data();
    m[0] = c;
    m[2] = s;
    m[6] = -s;
    m[8] = c;
    return mat3_rot;
}

Matrix RotationMatrix::RotateZ(float rad)
{
    Matrix mat3_rot = Matrix::Identity(3);
    const float c = std::cos(rad);
    const float s = std::sin(rad);
    float* m = mat3_rot.Data();
    m[0] = c;
    m[1] = -s;
    m[3] = s;
    m[4] = c;
    return mat3_rot;
}

Matrix RotationMatrix::NormalizeRotationMatrix(const Matrix mat3_rot)
{
    Matrix vec = RotationMatrix::ConvertRotationMatrix2Quaternion(mat3_rot);
    Matrix mat3_rot_normalized = RotationMatrix::ConvertQuaternion2RotationMatrix(vec[0], vec[1], vec[2], vec[3]);
    return mat3_rot_normalized;
}

Matrix RotationMatrix::ConvertAxisAngle2RotationMatrix(float x, float y, float z, float rad)
{
    /* Normalize */
    float d = x * x + y * y + z * z;
    d = std::sqrt(d);
    if (d <= 0.0f) return Matrix::Identity(3);

    x /= d;
    y /= d;
    z /= d;

    /* Rodrigues' rotation formula */
    /* http://www.euclideanspace.com/maths/geometry/rotations/conversions/angleToMatrix/index.htm */
    Matrix mat3_rot(3, 3);
    float* m = mat3_rot.Data();

    const float c = std::cos(rad);
    const float s = std::sin(rad);
    const float t = 1.0f - c;
    const float tx = t * x;
    const float ty = t * y;
    const float txy = tx * y;
    const float txz = tx * z;
    const float tyz = ty * z;
    const float xs = x * s;
    const float ys = y * s;
    const float zs = z * s;
    m[0] = tx * x + c;
    m[1] = txy - zs;
    m[2] = txz + ys;
    m[3] = txy + zs;
    m[4] = ty * y + c;
    m[5] = tyz - xs;
    m[6] = txz - ys;
    m[7] = tyz + xs;
    m[8] = t * z * z + c;

    return mat3_rot;

}

Matrix RotationMatrix::ConvertRotationVector2RotationMatrix(float x_rad, float y_rad, float z_rad)
{
    float rad = x_rad * x_rad + y_rad * y_rad + z_rad * z_rad;
    rad = std::sqrt(rad);
    if (rad <= 0.0f) return Matrix::Identity(3);

    float x = x_rad / rad;
    float y = y_rad / rad;
    float z = z_rad / rad;

    Matrix mat3_rot = ConvertAxisAngle2RotationMatrix(x, y, z, rad);
    return mat3_rot;
}

Matrix RotationMatrix::ConvertQuaternion2RotationMatrix(float x, float y, float z, float w)
{
    /* Normalize */
    float d = x * x + y * y + z * z + w * w;
    d = std::sqrt(d);
    x /= d;
    y /= d;
    z /= d;
    w /= d;

    /* http://www.euclideanspace.com/maths/geometry/rotations/conversions/quaternionToMatrix/index.htm */
    Matrix mat3_rot(3, 3);
    float* m = mat3_rot.Data();
    const float x2 = 2 * x;
    const float y2 = 2 * y;
    const float z2 = 2 * z;
    const float xx = x2 * x;
    const float yy = y2 * y;
    const float zz = z2 * z;
    const float xy = x2 * y;
    const float xz = x2 * z;
    const float yz = y2 * z;
    const float xw = x2 * w;
    const float yw = y2 * w;
    const float zw = z2 * w;
    m[0] = 1 - yy - zz;
    m[1] = xy - zw;
    m[2] = xz + yw;
    m[3] = xy + zw;
    m[4] = 1 - xx - zz;
    m[5] = yz - xw;
    m[6] = xz - yw;
    m[7] = yz + xw;
    m[8] = 1 - xx - yy;
    return mat3_rot;
}

Matrix RotationMatrix::ConvertEulerMobile2RotationMatrix(RotationMatrix::EULER_ORDER order, float x, float y, float z)
{
    switch (order) {
    case EULER_ORDER::XYZ:
    case EULER_ORDER::XZY:
    case EULER_ORDER::YXZ:
    case EULER_ORDER::YZX:
    case EULER_ORDER::ZXY:
    case EULER_ORDER::ZYX:
        break;
    default:
        return Matrix();
    }

    Matrix mat3_rot(3, 3);
    float* m = mat3_rot.Data();
    const float cx = std::cos(x);
    const float sx = std::sin(x);
    const float cy = std::cos(y);
    const float sy = std::sin(y);
    const float cz = std::cos(z);
    const float sz = std::sin(z);

    switch (order) {
    case EULER_ORDER::XYZ: {
        const float n_sx = -sx;
        const float n_sy = -sy;
        const float n_sz = -sz;
        const float sxsy = n_sx * n_sy;
        const float cxsy = cx * n_sy;
        m[0] = cy * cz;
        m[1] = cy * n_sz;
        m[2] = sy;
        m[3] = sxsy * cz + cx * sz;
        m[4] = sxsy * n_sz + cx * cz;
        m[5] = n_sx * cy;
        m[6] = cxsy * cz + sx * sz;
        m[7] = cxsy * n_sz + sx * cz;
        m[8] = cx * cy;
        break;
    }
    case EULER_ORDER::XZY: {
        const float n_sx = -sx;
        const float n_sy = -sy;
        const float cxsz = cx * sz;
        const float sxsz = sx * sz;
        m[0] = cz * cy;
        m[1] = -sz;
        m[2] = cz * sy;
        m[3] = cxsz * cy + n_sx * n_sy;
        m[4] = cx * cz;
        m[5] = cxsz * sy + n_sx * cy;
        m[6] = sxsz * cy + cx * n_sy;
        m[7] = sx * cz;
        m[8] = sxsz * sy + cx * cy;
        break;
    }
    case EULER_ORDER::YXZ: {
        const float n_sy = -sy;
        const float n_sz = -sz;
        const float sysx = sy * sx;
        const float cysx = cy * sx;
        m[0] = cy * cz + sysx * sz;
        m[1] = cy * n_sz + sysx * cz;
        m[2] = sy * cx;
        m[3] = cx * sz;
        m[4] = cx * cz;
        m[5] = -sx;
        m[6] = n_sy * cz + cysx * sz;
        m[7] = n_sy * n_sz + cysx * cz;
        m[8] = cy * cx;
        break;
    }
    case EULER_ORDER::YZX: {
        const float n_sx = -sx;
        const float n_sy = -sy;
        const float n_sz = -sz;
        const float cysz = cy * n_sz;
        const float sysz = n_sy * n_sz;
        m[0] = cy * cz;
        m[1] = cysz * cx + sy * sx;
        m[2] = cysz * n_sx + sy * cx;
        m[3] = sz;
        m[4] = cz * cx;
        m[5] = cz * n_sx;
        m[6] = n_sy * cz;
        m[7] = sysz * cx + cy * sx;
        m[8] = sysz * n_sx + cy * cx;
        break;
    }
    case EULER_ORDER::ZXY: {
        const float n_sx = -sx;
        const float n_sy = -sy;
        const float n_sz = -sz;
        const float szsx = n_sz * n_sx;
        const float czsx = cz * n_sx;
        m[0] = cz * cy + szsx * n_sy;
        m[1] = n_sz * cx;
        m[2] = cz * sy + szsx * cy;
        m[3] = sz * cy + czsx * n_sy;
        m[4] = cz * cx;
        m[5] = sz * sy + czsx * cy;
        m[6] = cx * n_sy;
        m[7] = sx;
        m[8] = cx * cy;
        break;
    }
    case EULER_ORDER::ZYX: {
        const float n_sx = -sx;
        const float n_sz = -sz;
        const float czsy = cz * sy;
        const float szsy = sz * sy;
        m[0] = cz * cy;
        m[1] = n_sz * cx + czsy * sx;
        m[2] = n_sz * n_sx + czsy * cx;
        m[3] = sz * cy;
        m[4] = cz * cx + szsy * sx;
        m[5] = cz * n_sx + szsy * cx;
        m[6] = -sy;
        m[7] = cy * sx;
        m[8] = cy * cx;
        break;
    }
    }
    return mat3_rot;
}

Matrix RotationMatrix::ConvertEulerFixed2RotationMatrix(RotationMatrix::EULER_ORDER order, float x, float y, float z)
{
    switch (order) {
    case EULER_ORDER::XYZ:
        return ConvertEulerMobile2RotationMatrix(EULER_ORDER::ZYX, x, y, z);
    case EULER_ORDER::XZY:
        return ConvertEulerMobile2RotationMatrix(EULER_ORDER::YZX, x, y, z);
    case EULER_ORDER::YXZ:
        return ConvertEulerMobile2RotationMatrix(EULER_ORDER::ZXY, x, y, z);
    case EULER_ORDER::YZX:
        return ConvertEulerMobile2RotationMatrix(EULER_ORDER::XZY, x, y, z);
    case EULER_ORDER::ZXY:
        return ConvertEulerMobile2RotationMatrix(EULER_ORDER::YXZ, x, y, z);
    case EULER_ORDER::ZYX:
        return ConvertEulerMobile2RotationMatrix(EULER_ORDER::XYZ, x, y, z);
    }
    return Matrix();
}


Matrix RotationMatrix::ConvertRotationMatrix2RotationVector(const Matrix& mat3_rot)
{
    Matrix vec3 = Matrix(3, 1);

    Matrix vec4_axisangle = ConvertRotationMatrix2AxisAngle(mat3_rot);
    vec3[0] = vec4_axisangle[0] * vec4_axisangle[3];
    vec3[1] = vec4_axisangle[1] * vec4_axisangle[3];
    vec3[2] = vec4_axisangle[2] * vec4_axisangle[3];
    return vec3;
}

Matrix RotationMatrix::ConvertRotationMatrix2AxisAngle(const Matrix& mat3_rot)
{
    Matrix vec4 = Matrix(4, 1);
    /* http://www.euclideanspace.com/maths/geometry/rotations/conversions/matrixToAngle/ */
    const float dx = mat3_rot(2, 1) - mat3_rot(1, 2);
    const float dy = mat3_rot(0, 2) - mat3_rot(2, 0);
    const float dz = mat3_rot(1, 0) - mat3_rot(0, 1);
    const float d = static_cast<float>(std::sqrt(
        static_cast<double>(dx) * dx
        + static_cast<double>(dy) * dy
        + static_cast<double>(dz) * dz
    ));
    if (d > 0) {
        float* out = vec4.Data();
        out[0] = dx / d;
        out[1] = dy / d;
        out[2] = dz / d;
        out[3] = std::acos((mat3_rot(0, 0) + mat3_rot(1, 1) + mat3_rot(2, 2) - 1) / 2);
    }

    return vec4;
}

Matrix RotationMatrix::ConvertRotationMatrix2Quaternion(const Matrix& mat3_rot)
{
    /* http://www.euclideanspace.com/maths/geometry/rotations/conversions/matrixToQuaternion/index.htm */
    Matrix vec4 = Matrix(4, 1);
    
    float tr = mat3_rot(0, 0) + mat3_rot(1, 1) + mat3_rot(2, 2);
    if (tr > 0) {
        float S = std::sqrt(tr + 1.0f) * 2;
        vec4[3] = 0.25f * S;
        vec4[0] = (mat3_rot(2, 1) - mat3_rot(1, 2)) / S;
        vec4[1] = (mat3_rot(0, 2) - mat3_rot(2, 0)) / S;
        vec4[2] = (mat3_rot(1, 0) - mat3_rot(0, 1)) / S;
    } else if ((mat3_rot(0, 0) > mat3_rot(1, 1)) & (mat3_rot(0, 0) > mat3_rot(2, 2))) {
        float S = std::sqrt(1.0f + mat3_rot(0, 0) - mat3_rot(1, 1) - mat3_rot(2, 2)) * 2;
        vec4[3] = (mat3_rot(2, 1) - mat3_rot(1, 2)) / S; 
        vec4[0] = 0.25f * S;
        vec4[1] = (mat3_rot(0, 1) + mat3_rot(1, 0)) / S;
        vec4[2] = (mat3_rot(0, 2) + mat3_rot(2, 0)) / S;
    } else if (mat3_rot(1, 1) > mat3_rot(2, 2)) {
        float S = std::sqrt(1.0f + mat3_rot(1, 1) - mat3_rot(0, 0) - mat3_rot(2, 2)) * 2;
        vec4[3] = (mat3_rot(0, 2) - mat3_rot(2, 0)) / S;
        vec4[0] = (mat3_rot(0, 1) + mat3_rot(1, 0)) / S;
        vec4[1] = 0.25f * S; 
        vec4[2] = (mat3_rot(1, 2) + mat3_rot(2, 1)) / S;
    } else {
        float S = std::sqrt(1.0f + mat3_rot(2, 2) - mat3_rot(0, 0) - mat3_rot(1, 1)) * 2;
        vec4[3] = (mat3_rot(1, 0) - mat3_rot(0, 1)) / S;
        vec4[0] = (mat3_rot(0, 2) + mat3_rot(2, 0)) / S;
        vec4[1] = (mat3_rot(1, 2) + mat3_rot(2, 1)) / S;
        vec4[2] = 0.25f * S; 
    }
  
    return vec4;
}

Matrix RotationMatrix::ConvertRotationMatrix2EulerMobile(RotationMatrix::EULER_ORDER order, const Matrix& mat3_rot)
{
    /* https://github.com/mrdoob/three.js/blob/cab469bc0dad1f79b83a7b8c3c51dcf9d7291622/src/math/Euler.js#L104 */
    Matrix vec3 = Matrix(3, 1);
    switch (order) {
    case EULER_ORDER::XYZ:
        vec3[1] = std::asin(clamp_one(mat3_rot(0, 2)));
        if (std::abs(mat3_rot(0, 2)) < ALMOST_ONE) {
            vec3[0] = std::atan2(-mat3_rot(1, 2), mat3_rot(2, 2));
            vec3[2] = std::atan2(-mat3_rot(0, 1), mat3_rot(0, 0));
        } else {
            vec3[0] = std::atan2(mat3_rot(2, 1), mat3_rot(1, 1));
            vec3[2] = 0;
        }
        break;
    case EULER_ORDER::XZY:
        vec3[2] = std::asin(clamp_one(-mat3_rot(0, 1)));
        if (std::abs(mat3_rot(0, 1)) < ALMOST_ONE) {
            vec3[0] = std::atan2(mat3_rot(2, 1), mat3_rot(1, 1));
            vec3[1] = std::atan2(mat3_rot(0, 2), mat3_rot(0, 0));
        } else {
            vec3[0] = 0;
            vec3[1] = std::atan2(-mat3_rot(1, 2), mat3_rot(2, 2));
        }
        break;
        break;
    case EULER_ORDER::YXZ:
        vec3[0] = std::asin(clamp_one(-mat3_rot(1, 2)));
        if (std::abs(mat3_rot(1, 2)) < ALMOST_ONE) {
            vec3[1] = std::atan2(mat3_rot(0, 2), mat3_rot(2, 2));
            vec3[2] = std::atan2(mat3_rot(1, 0), mat3_rot(1, 1));
        } else {
            vec3[1] = std::atan2(-mat3_rot(2, 0), mat3_rot(0, 0));
            vec3[2] = 0;
        }
        break;
    case EULER_ORDER::YZX:
        vec3[2] = std::asin(clamp_one(mat3_rot(1, 0)));
        if (std::abs(mat3_rot(1, 0)) < ALMOST_ONE) {
            vec3[0] = std::atan2(-mat3_rot(1, 2), mat3_rot(1, 1));
            vec3[1] = std::atan2(-mat3_rot(2, 0), mat3_rot(0, 0));
        } else {
            vec3[0] = 0;
            vec3[1] = std::atan2(mat3_rot(0, 2), mat3_rot(2, 2));
        }
        break;
    case EULER_ORDER::ZXY:
        vec3[0] = std::asin(clamp_one(mat3_rot(2, 1)));
        if (std::abs(mat3_rot(2, 1)) < ALMOST_ONE) {
            vec3[1] = std::atan2(-mat3_rot(2, 0), mat3_rot(2, 2));
            vec3[2] = std::atan2(-mat3_rot(0, 1), mat3_rot(1, 1));
        } else {
            vec3[1] = 0;
            vec3[2] = std::atan2(mat3_rot(1, 0), mat3_rot(0, 0));
        }
        break;
    case EULER_ORDER::ZYX:
        vec3[1] = std::asin(clamp_one(-mat3_rot(2, 0)));
        if (std::abs(mat3_rot(2, 0)) < ALMOST_ONE) {
            vec3[0] = std::atan2(mat3_rot(2, 1), mat3_rot(2, 2));
            vec3[2] = std::atan2(mat3_rot(1, 0), mat3_rot(0, 0));
        } else {
            vec3[0] = 0;
            vec3[2] = std::atan2(-mat3_rot(0, 1), mat3_rot(1, 1));
        }
        break;
    }
    return vec3;
}
Matrix RotationMatrix::ConvertRotationMatrix2EulerFixed(RotationMatrix::EULER_ORDER order, const Matrix& mat3_rot)
{
    /* https://github.com/mrdoob/three.js/blob/cab469bc0dad1f79b83a7b8c3c51dcf9d7291622/src/math/Euler.js#L104 */
    Matrix vec3 = Matrix(3, 1);
    switch (order) {
    case EULER_ORDER::XYZ:
        vec3[1] = std::asin(clamp_one(-mat3_rot(2, 0)));
        if (std::abs(mat3_rot(2, 0)) < ALMOST_ONE) {
            vec3[0] = std::atan2(mat3_rot(2, 1), mat3_rot(2, 2));
            vec3[2] = std::atan2(mat3_rot(1, 0), mat3_rot(0, 0));
        } else {
            vec3[0] = 0;
            vec3[2] = std::atan2(-mat3_rot(0, 1), mat3_rot(1, 1));
        }
        break;
    case EULER_ORDER::XZY:
        vec3[2] = std::asin(clamp_one(mat3_rot(1, 0)));
        if (std::abs(mat3_rot(1, 0)) < ALMOST_ONE) {
            vec3[0] = std::atan2(-mat3_rot(1, 2), mat3_rot(1, 1));
            vec3[1] = std::atan2(-mat3_rot(2, 0), mat3_rot(0, 0));
        } else {
            vec3[0] = 0;
            vec3[1] = std::atan2(mat3_rot(0, 2), mat3_rot(2, 2));
        }
        break;
    case EULER_ORDER::YXZ:
        vec3[0] = std::asin(clamp_one(mat3_rot(2, 1)));
        if (std::abs(mat3_rot(2, 1)) < ALMOST_ONE) {
            vec3[1] = std::atan2(-mat3_rot(2, 0), mat3_rot(2, 2));
            vec3[2] = std::atan2(-mat3_rot(0, 1), mat3_rot(1, 1));
        } else {
            vec3[1] = 0;
            vec3[2] = std::atan2(mat3_rot(1, 0), mat3_rot(0, 0));
        }
        break;
    case EULER_ORDER::YZX:
        vec3[2] = std::asin(clamp_one(-mat3_rot(0, 1)));
        if (std::abs(mat3_rot(0, 1)) < ALMOST_ONE) {
            vec3[0] = std::atan2(mat3_rot(2, 1), mat3_rot(1, 1));
            vec3[1] = std::atan2(mat3_rot(0, 2), mat3_rot(0, 0));
        } else {
            vec3[0] = 0;
            vec3[1] = std::atan2(-mat3_rot(1, 2), mat3_rot(2, 2));
        }
        break;
    case EULER_ORDER::ZXY:
        vec3[0] = std::asin(clamp_one(-mat3_rot(1, 2)));
        if (std::abs(mat3_rot(1, 2)) < ALMOST_ONE) {
            vec3[1] = std::atan2(mat3_rot(0, 2), mat3_rot(2, 2));
            vec3[2] = std::atan2(mat3_rot(1, 0), mat3_rot(1, 1));
        } else {
            vec3[1] = std::atan2(-mat3_rot(2, 0), mat3_rot(0, 0));
            vec3[2] = 0;
        }
        break;
    case EULER_ORDER::ZYX:
        vec3[1] = std::asin(clamp_one(mat3_rot(0, 2)));
        if (std::abs(mat3_rot(0, 2)) < ALMOST_ONE) {
            vec3[0] = std::atan2(-mat3_rot(1, 2), mat3_rot(2, 2));
            vec3[2] = std::atan2(-mat3_rot(0, 1), mat3_rot(0, 0));
        } else {
            vec3[0] = std::atan2(mat3_rot(2, 1), mat3_rot(1, 1));
            vec3[2] = 0;
        }
        break;
    }
    return vec3;
}


/* Note: xyz is not on OpenGL coordinate */
Matrix RotationMatrix::ConvertXYZ2PolarCoordinate(float x, float y, float z)
{
    Matrix vec3 = Matrix(3, 1);
    float r = std::sqrt(x * x + y * y + z * z);
    if (r == 0) return vec3;
    float theta_rad = 0;
    theta_rad = std::acos(z / r);
    float phi_rad = 0;
    phi_rad = std::acos(x / std::sqrt(x * x + y * y));
    if (y < 0) phi_rad *= -1;
    vec3[0] = r;
    vec3[1] = theta_rad;
    vec3[2] = phi_rad;
    return vec3;
}

/* Note: xyz is not on OpenGL coordinate */
Matrix RotationMatrix::ConvertPolarCoordinate2XYZ(float r, float theta_rad, float phi_rad)
{
    Matrix vec3 = Matrix(3, 1);
    const float r_sin_theta = r * std::sin(theta_rad);
    float* out = vec3.Data();
    out[0] = r_sin_theta * std::cos(phi_rad);
    out[1] = r_sin_theta * std::sin(phi_rad);
    out[2] = r * std::cos(theta_rad);
    return vec3;
}
