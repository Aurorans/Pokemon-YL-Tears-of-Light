

#define HSD_FILE_NAME "mtx.c"


#define HSD_MtxInverseConcat HSD_MtxInverseConcat_hdr

#ifdef __MWERKS__
#define _MATH_H_
double sin(double x);
double cos(double x);
double __fabs(double x);
float sqrtf(float x);
#else
#include <math.h>
#endif
#include <sysdolphin/baselib/mtx.h>
#include "game/gc_fused.h"
#undef HSD_MtxInverseConcat

#include <sysdolphin/baselib/debug.h>

#pragma pool_strings off

#undef sinf
#undef cosf
#undef asinf
#undef atan2f
#define sinf(x) ((f32) sin(x))
#define cosf(x) ((f32) cos(x))
#define asinf(x) ((f32) asin(x))
#define atan2f(y, x) ((f32) atan2(y, x))

#define EPSILON 0.0000000001f
#define FLOAT_MIN 1.1754943E-38f

extern f32 __float_epsilon[];

static inline f32 recipSafe(f32 x)
{
    if (x >= 0.0f) {
        return 1.0f / (x + __float_epsilon[0]);
    }
    return 1.0f / (x - __float_epsilon[0]);
}

Mtx HSD_identityMtx = { { 1.0F, 0.0F, 0.0F, 0.0F }, { 0.0F, 1.0F, 0.0F, 0.0F }, { 0.0F, 0.0F, 1.0F, 0.0F } };

static HSD_ObjAllocData vec_alloc_data;
static HSD_ObjAllocData mtx_alloc_data;

double asin(double x);
double atan2(double y, double x);

#ifdef __cplusplus
extern "C" int __float_nan[];
#else
extern int __float_nan[];
#endif
extern int __float_min[];
#define XD_NAN (*(f32*) __float_nan)
#define XD_FLOAT_MIN (*(f32*) __float_min)

static inline int mtxFpClassify(f32 x)
{
    switch ((*(int*) &x) & 0x7f800000) {
    case 0x7f800000:
        if ((*(int*) &x) & 0x007fffff) {
            return 1;
        } else {
            return 2;
        }
    case 0:
        if ((*(int*) &x) & 0x007fffff) {
            return 5;
        } else {
            return 3;
        }
    }
    return 4;
}


static inline f32 mtxSqrtf(f32 x)
{
    static const f64 _half = .5;
    static const f64 _three = 3.0;

    if (x > 0.0f) {
        f64 guess = __frsqrte((f64) x);
        guess = _half * guess * (_three - guess * guess * x);
        guess = _half * guess * (_three - guess * guess * x);
        guess = _half * guess * (_three - guess * guess * x);
        return (f32) (x * guess);
    } else if (x < 0.0) {
        return XD_NAN;
    } else if (mtxFpClassify(x) == 1) {
        return XD_NAN;
    }
    return x;
}

static inline f32 calcVal(f32 x, f32 y)
{
    if (x == 0.0f) {
        return y >= 0.0f ? 1.5707963267948966f : -1.5707963267948966f;
    }
    return (f32) atan2(y, x);
}

static inline f32 mtxDeterminant(Mtx m)
{
    f32 det;

    det = m[2][0] * (m[0][1] * m[1][2]);
    det += m[2][2] * (m[0][0] * m[1][1]);
    det += m[2][1] * (m[0][2] * m[1][0]);
    det -= m[0][2] * (m[2][0] * m[1][1]);
    det -= m[2][2] * (m[1][0] * m[0][1]);
    det -= m[1][2] * (m[0][0] * m[2][1]);
    return det;
}

int HSD_MtxInverseConcat(Mtx inv, Mtx src, Mtx dst)
{
    Mtx result;
    f32 determinant;
    f32 reciprocal;
    f32 inverse00, inverse01, inverse02;
    f32 inverse10, inverse11, inverse12;
    f32 inverse20, inverse21, inverse22;
    f32 inverse03, inverse13, inverse23;

    determinant = inv[0][0] * inv[1][1] * inv[2][2]
                + inv[0][1] * inv[1][2] * inv[2][0]
                + inv[0][2] * inv[1][0] * inv[2][1]
                - inv[2][0] * inv[1][1] * inv[0][2]
                - inv[1][0] * inv[0][1] * inv[2][2]
                - inv[0][0] * inv[2][1] * inv[1][2];
    if (determinant == 0.0f) {
        return 0;
    }
    reciprocal = 1.0f / determinant;
    inverse00 = (inv[1][1] * inv[2][2] - inv[2][1] * inv[1][2]) * reciprocal;
    inverse01 = -(inv[0][1] * inv[2][2] - inv[2][1] * inv[0][2]) * reciprocal;
    inverse02 = (inv[0][1] * inv[1][2] - inv[1][1] * inv[0][2]) * reciprocal;
    inverse10 = -(inv[1][0] * inv[2][2] - inv[2][0] * inv[1][2]) * reciprocal;
    inverse11 = (inv[0][0] * inv[2][2] - inv[2][0] * inv[0][2]) * reciprocal;
    inverse12 = -(inv[0][0] * inv[1][2] - inv[1][0] * inv[0][2]) * reciprocal;
    inverse20 = (inv[1][0] * inv[2][1] - inv[2][0] * inv[1][1]) * reciprocal;
    inverse21 = -(inv[0][0] * inv[2][1] - inv[2][0] * inv[0][1]) * reciprocal;
    inverse22 = (inv[0][0] * inv[1][1] - inv[1][0] * inv[0][1]) * reciprocal;
    inverse03 = -inverse00 * inv[0][3] - inverse01 * inv[1][3] - inverse02 * inv[2][3];
    inverse13 = -inverse10 * inv[0][3] - inverse11 * inv[1][3] - inverse12 * inv[2][3];
    inverse23 = -inverse20 * inv[0][3] - inverse21 * inv[1][3] - inverse22 * inv[2][3];
    if (inv == dst || src == dst) {
        result[0][0] = inverse00 * src[0][0] + inverse01 * src[1][0] + inverse02 * src[2][0];
        result[0][1] = inverse00 * src[0][1] + inverse01 * src[1][1] + inverse02 * src[2][1];
        result[0][2] = inverse00 * src[0][2] + inverse01 * src[1][2] + inverse02 * src[2][2];
        result[0][3] = inverse03 + (inverse00 * src[0][3] + inverse01 * src[1][3] + inverse02 * src[2][3]);
        result[1][0] = inverse10 * src[0][0] + inverse11 * src[1][0] + inverse12 * src[2][0];
        result[1][1] = inverse10 * src[0][1] + inverse11 * src[1][1] + inverse12 * src[2][1];
        result[1][2] = inverse10 * src[0][2] + inverse11 * src[1][2] + inverse12 * src[2][2];
        result[1][3] = inverse13 + (inverse10 * src[0][3] + inverse11 * src[1][3] + inverse12 * src[2][3]);
        result[2][0] = inverse20 * src[0][0] + inverse21 * src[1][0] + inverse22 * src[2][0];
        result[2][1] = inverse20 * src[0][1] + inverse21 * src[1][1] + inverse22 * src[2][1];
        result[2][2] = inverse20 * src[0][2] + inverse21 * src[1][2] + inverse22 * src[2][2];
        result[2][3] = inverse23 + (inverse20 * src[0][3] + inverse21 * src[1][3] + inverse22 * src[2][3]);
        MTXCopy(result, dst);
    } else {
        dst[0][0] = inverse00 * src[0][0] + inverse01 * src[1][0] + inverse02 * src[2][0];
        dst[0][1] = inverse00 * src[0][1] + inverse01 * src[1][1] + inverse02 * src[2][1];
        dst[0][2] = inverse00 * src[0][2] + inverse01 * src[1][2] + inverse02 * src[2][2];
        dst[0][3] = inverse03 + (inverse00 * src[0][3] + inverse01 * src[1][3] + inverse02 * src[2][3]);
        dst[1][0] = inverse10 * src[0][0] + inverse11 * src[1][0] + inverse12 * src[2][0];
        dst[1][1] = inverse10 * src[0][1] + inverse11 * src[1][1] + inverse12 * src[2][1];
        dst[1][2] = inverse10 * src[0][2] + inverse11 * src[1][2] + inverse12 * src[2][2];
        dst[1][3] = inverse13 + (inverse10 * src[0][3] + inverse11 * src[1][3] + inverse12 * src[2][3]);
        dst[2][0] = inverse20 * src[0][0] + inverse21 * src[1][0] + inverse22 * src[2][0];
        dst[2][1] = inverse20 * src[0][1] + inverse21 * src[1][1] + inverse22 * src[2][1];
        dst[2][2] = inverse20 * src[0][2] + inverse21 * src[1][2] + inverse22 * src[2][2];
        dst[2][3] = inverse23 + (inverse20 * src[0][3] + inverse21 * src[1][3] + inverse22 * src[2][3]);
    }
    return 1;
}

void HSD_MtxGetRotation(Mtx m, Vec3* vec)
{
    f32 length0;
    f32 length1;
    f32 length2;
    f32 test;
    f32 angle;

    length0 = mtxSqrtf(m[0][0] * m[0][0] + m[1][0] * m[1][0] + m[2][0] * m[2][0]);
    if (!(length0 < XD_FLOAT_MIN)) {
        length1 = mtxSqrtf(m[0][1] * m[0][1] + m[1][1] * m[1][1] + m[2][1] * m[2][1]);
        if (!(length1 < XD_FLOAT_MIN)) {
            length2 = mtxSqrtf(m[0][2] * m[0][2] + m[1][2] * m[1][2] + m[2][2] * m[2][2]);
            if (!(length2 < XD_FLOAT_MIN)) {
                test = -m[2][0] / length0;
                if (test >= 1.0f) {
                    angle = 1.5707963267948966f;
                } else if (test <= -1.0f) {
                    angle = -1.5707963267948966f;
                } else {
                    angle = (f32) asin(test);
                }
                vec->y = angle;

                if ((f32) cos(vec->y) >= XD_FLOAT_MIN) {
                    f32 y = m[2][1] / length1;
                    f32 x = m[2][2] / length2;

                    vec->x = calcVal(x, y);
                    vec->z = calcVal(m[0][0], m[1][0]);
                    return;
                }

                vec->x = calcVal(m[1][1], m[0][1]);
                vec->z = 0.0f;
                return;
            }
        }
    }

    vec->x = 0.0f;
    vec->y = 0.0f;
    vec->z = 0.0f;
}

void HSD_MtxGetRotationMtx(Mtx m, Mtx out, char a, char b)
{
    Vec3 cx, cy, cz;
    switch (a) {
    case 'X':
    case 'x':
        HSD_MtxColVec(m, 0, &cx);
        VECNormalize(&cx, &cx);
        switch (b) {
        case 'Z':
        case 'z':
            HSD_MtxColVec(m, 2, &cz);
            VECNormalize(&cz, &cz);
            VECCrossProduct(&cz, &cx, &cy);
            VECCrossProduct(&cx, &cy, &cz);
            break;
        default:
            HSD_MtxColVec(m, 1, &cy);
            VECNormalize(&cy, &cy);
            VECCrossProduct(&cx, &cy, &cz);
            VECCrossProduct(&cz, &cx, &cy);
            break;
        }
        break;
    case 'Y':
    case 'y':
        HSD_MtxColVec(m, 1, &cy);
        VECNormalize(&cy, &cy);
        switch (b) {
        case 'X':
        case 'x':
            HSD_MtxColVec(m, 0, &cx);
            VECNormalize(&cx, &cx);
            VECCrossProduct(&cx, &cy, &cz);
            VECCrossProduct(&cy, &cz, &cx);
            break;
        default:
            HSD_MtxColVec(m, 2, &cz);
            VECNormalize(&cz, &cz);
            VECCrossProduct(&cy, &cz, &cx);
            VECCrossProduct(&cx, &cy, &cz);
            break;
        }
        break;
    default:
        HSD_MtxColVec(m, 2, &cz);
        VECNormalize(&cz, &cz);
        switch (b) {
        case 'Y':
        case 'y':
            HSD_MtxColVec(m, 1, &cy);
            VECNormalize(&cy, &cy);
            VECCrossProduct(&cy, &cz, &cx);
            VECCrossProduct(&cz, &cx, &cy);
            break;
        default:
            HSD_MtxColVec(m, 0, &cx);
            VECNormalize(&cx, &cx);
            VECCrossProduct(&cz, &cx, &cy);
            VECCrossProduct(&cy, &cz, &cx);
            break;
        }
        break;
    }
    HSD_MtxSetColVec(out, 0, &cx);
    HSD_MtxSetColVec(out, 1, &cy);
    HSD_MtxSetColVec(out, 2, &cz);
    out[0][3] = 0;
    out[1][3] = 0;
    out[2][3] = 0;
}


void HSD_MtxGetTranslate(Mtx mat, Vec3* vec)
{
    vec->x = mat[0][3];
    vec->y = mat[1][3];
    vec->z = mat[2][3];
}

void HSD_MtxGetScale(Mtx m, Vec3* scale)
{
    Vec3 x;
    Vec3 y;
    Vec3 z;
    Vec3 projection;
    f32 x_sq;
    f32 y_sq;
    f32 z_sq;

    x.x = m[0][0];
    x.y = m[1][0];
    x.z = m[2][0];

    x_sq = PSVECSquareMag(&x);
    if (x_sq > EPSILON) {
        f32 x_inv_mag = mtxSqrtf(1.0f / x_sq);
        scale->x = 1.0f / x_inv_mag;
        PSVECScale(&x, &x, x_inv_mag);

        y.x = m[0][1];
        y.y = m[1][1];
        y.z = m[2][1];
        PSVECScale(&x, &projection, PSVECDotProduct(&x, &y));
        PSVECSubtract(&y, &projection, &y);

        y_sq = PSVECSquareMag(&y);
        if (y_sq > EPSILON) {
            f32 y_inv_mag = mtxSqrtf(1.0f / y_sq);
            scale->y = 1.0f / y_inv_mag;
            PSVECScale(&y, &y, y_inv_mag);

            z.x = m[0][2];
            z.y = m[1][2];
            z.z = m[2][2];
            PSVECScale(&y, &projection, PSVECDotProduct(&y, &z));
            PSVECSubtract(&z, &projection, &z);
            PSVECScale(&x, &projection, PSVECDotProduct(&x, &z));
            PSVECSubtract(&z, &projection, &z);

            z_sq = PSVECSquareMag(&z);
            if (z_sq > EPSILON) {
                f64 negative;

                scale->z = mtxSqrtf(z_sq);
                PSVECCrossProduct(&y, &z, &projection);
                if (PSVECDotProduct(&x, &projection) < 0.0) {
                    scale->x = (f32) (scale->x * (negative = -1.0));
                    scale->y = (f32) (scale->y * negative);
                    scale->z = (f32) (scale->z * negative);
                }
            } else {
                scale->z = 0.0f;
            }
        } else {
            scale->y = 0.0f;
            z.x = m[0][2];
            z.y = m[1][2];
            z.z = m[2][2];
            PSVECScale(&x, &projection, PSVECDotProduct(&x, &z));
            PSVECSubtract(&z, &projection, &z);

            z_sq = PSVECSquareMag(&z);
            if (z_sq > EPSILON) {
                scale->z = mtxSqrtf(z_sq);
            } else {
                scale->z = 0.0f;
            }
        }
    } else {
        scale->x = 0.0f;
        y.x = m[0][1];
        y.y = m[1][1];
        y.z = m[2][1];

        y_sq = PSVECSquareMag(&y);
        if (y_sq > EPSILON) {
            f32 y_inv_mag = mtxSqrtf(1.0f / y_sq);
            scale->y = 1.0f / y_inv_mag;
            PSVECScale(&y, &y, y_inv_mag);

            z.x = m[0][2];
            z.y = m[1][2];
            z.z = m[2][2];
            PSVECScale(&y, &projection, PSVECDotProduct(&y, &z));
            PSVECSubtract(&z, &projection, &z);
            scale->z = PSVECMag(&z);
        } else {
            scale->y = 0.0f;
            z.x = m[0][2];
            z.y = m[1][2];
            z.z = m[2][2];
            scale->z = PSVECMag(&z);
        }
    }
}



f32 mtxStrippedFlip(f32 v)
{
    return (f32) (v * -1.0);
}

f32 mtxStrippedIsNegative(Vec3* a, Vec3* b)
{
    if (PSVECDotProduct(a, b) < 0.0) {
        return 1.0f;
    }
    return 0.0f;
}

void HSD_MkRotationMtx(Mtx arg0, Vec3* arg1)
{
    f32 sinX;
    f32 cosX;
    f32 sinY;
    f32 cosY;
    f32 sinZ;
    f32 cosZ;
    f32 temp1;
    f32 temp2;

    sinX = sinf(arg1->x);
    cosX = cosf(arg1->x);
    sinY = sinf(arg1->y);
    cosY = cosf(arg1->y);
    sinZ = sinf(arg1->z);
    cosZ = cosf(arg1->z);

    temp1 = sinX * sinY;
    arg0[0][0] = cosY * cosZ;
    arg0[1][0] = cosY * sinZ;
    arg0[2][0] = -sinY;
    temp2 = cosX * sinY;
    arg0[0][1] = GC_MSUB(cosZ, temp1, (cosX * sinZ));
    arg0[1][1] = GC_MADD(sinZ, temp1, (cosX * cosZ));
    arg0[2][1] = sinX * cosY;
    arg0[0][2] = GC_MADD(cosZ, temp2, (sinX * sinZ));
    arg0[1][2] = GC_MSUB(sinZ, temp2, (sinX * cosZ));
    arg0[2][2] = cosX * cosY;
    arg0[0][3] = 0;
    arg0[1][3] = 0;
    arg0[2][3] = 0;
}

void HSD_MtxSRT(Mtx m, Vec3* scale, Vec3* rotation, Vec3* translation, Vec3* parent_scale)
{
    f32 sx, cx, sy, cy, sz, cz;
    f32 py, px, pz;
    f32 ix, iy, iz;
    f32 xx, xy, xz, yx, yy, yz, zx, zy, zz;
    sx = sinf(rotation->x);
    cx = cosf(rotation->x);
    sy = sinf(rotation->y);
    cy = cosf(rotation->y);
    sz = sinf(rotation->z);
    cz = cosf(rotation->z);
    xx = yx = zx = scale->x;
    xy = yy = zy = scale->y;
    xz = yz = zz = scale->z;
    if (parent_scale) {
        px = parent_scale->x;
        ix = recipSafe(px);
        py = parent_scale->y;
        iy = recipSafe(py);
        pz = parent_scale->z;
        iz = recipSafe(pz);
        xy *= py * ix;
        xz *= pz * ix;
        yx *= px * iy;
        yz *= pz * iy;
        zx *= px * iz;
        zy *= py * iz;
    }
    m[0][0] = cz * (xx * cy);
    m[1][0] = sz * (yx * cy);
    m[2][0] = -zx * sy;
    m[0][1] = xy * (cz * (sx * sy) - cx * sz);
    m[1][1] = yy * (sz * (sx * sy) + cx * cz);
    m[2][1] = cy * (zy * sx);
    m[0][2] = xz * (cz * (cx * sy) + sx * sz);
    m[1][2] = yz * (sz * (cx * sy) - sx * cz);
    m[2][2] = cy * (zz * cx);
    m[0][3] = translation->x;
    m[1][3] = translation->y;
    m[2][3] = translation->z;
}

void HSD_MtxSRTQuat(Mtx arg0, Vec3* arg1, Quaternion* arg2, Vec3* arg3,
                    Vec3* arg4)
{
    Mtx temp;

    MTXScale(arg0, arg1->x, arg1->y, arg1->z);
    MTXQuat(temp, arg2);

    if (arg4 != NULL) {
        f32 rx = recipSafe(arg4->x);
        f32 ry = recipSafe(arg4->y);
        f32 rz = recipSafe(arg4->z);

        temp[0][1] = temp[0][1] * (arg4->y * rx);
        temp[0][2] = temp[0][2] * (arg4->y * rx);
        temp[1][0] = temp[1][0] * (arg4->x * ry);
        temp[1][2] = temp[1][2] * (arg4->z * ry);
        temp[2][0] = temp[2][0] * (arg4->x * rz);
        temp[2][1] = temp[2][1] * (arg4->y * rz);
    }

    MTXConcat(temp, arg0, arg0);
    arg0[0][3] = arg3->x;
    arg0[1][3] = arg3->y;
    arg0[2][3] = arg3->z;
}


void HSD_MtxScaledAdd(Mtx arg0, Mtx arg1, Mtx arg2, f32 arg3)
{
    f32* arr0 = (&arg0[0][0]);
    f32* arr1 = (&arg1[0][0]);
    f32* arr2 = (&arg2[0][0]);

    *arr2++ = GC_MADDR(*arr1++, arg3, *arr0++);
    *arr2++ = GC_MADDR(*arr1++, arg3, *arr0++);
    *arr2++ = GC_MADDR(*arr1++, arg3, *arr0++);
    *arr2++ = GC_MADDR(*arr1++, arg3, *arr0++);

    *arr2++ = GC_MADDR(*arr1++, arg3, *arr0++);
    *arr2++ = GC_MADDR(*arr1++, arg3, *arr0++);
    *arr2++ = GC_MADDR(*arr1++, arg3, *arr0++);
    *arr2++ = GC_MADDR(*arr1++, arg3, *arr0++);

    *arr2++ = GC_MADDR(*arr1++, arg3, *arr0++);
    *arr2++ = GC_MADDR(*arr1++, arg3, *arr0++);
    *arr2++ = GC_MADDR(*arr1++, arg3, *arr0++);
    *arr2++ = GC_MADDR(*arr1++, arg3, *arr0++);
}

void HSD_VecGetOrthogonal(Vec3* in, Vec3* out)
{
    Vec3 axis;
    if (in->x <= in->y) {
        if (in->x <= in->z) {
            axis.x = 1.0f; axis.y = 0.0f; axis.z = 0.0f;
            VECCrossProduct(&axis, in, out);
        } else {
            axis.x = 0.0f; axis.y = 0.0f; axis.z = 1.0f;
            VECCrossProduct(&axis, in, out);
        }
    } else if (in->y <= in->z) {
        axis.x = 0.0f; axis.y = 1.0f; axis.z = 0.0f;
        VECCrossProduct(&axis, in, out);
    } else {
        axis.x = 0.0f; axis.y = 0.0f; axis.z = 1.0f;
        VECCrossProduct(&axis, in, out);
    }
}

void* HSD_VecAlloc(void)
{
    void* vec = HSD_ObjAlloc(&vec_alloc_data);

    HSD_ASSERT(0x38c, vec);

    return vec;
}

void HSD_VecFree(void* arg0)
{
    if (arg0 != NULL) {
        HSD_ObjFree(&vec_alloc_data, arg0);
    }
}

void* HSD_MtxAlloc(void)
{
    void* mtx;

    mtx = HSD_ObjAlloc(&mtx_alloc_data);
    HSD_ASSERT(0x3ab, mtx);
    return mtx;
}

void HSD_MtxFree(void* arg0)
{
    if (arg0 != NULL) {
        HSD_ObjFree(&mtx_alloc_data, arg0);
    }
}

HSD_ObjAllocData* HSD_VecGetAllocData(void)
{
    return &vec_alloc_data;
}

void HSD_VecInitAllocData(void)
{
    HSD_ObjAllocInit(HSD_VecGetAllocData(), sizeof(Vec), 4);
}

HSD_ObjAllocData* HSD_MtxGetAllocData(void)
{
    return &mtx_alloc_data;
}

void HSD_MtxInitAllocData(void)
{
    HSD_ObjAllocInit(HSD_MtxGetAllocData(), sizeof(Mtx), 4);
}
