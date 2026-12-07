#include <dolphin/types.h>
#include "game/gc_fused.h"

struct tagGScol4ub {
    u8 r, g, b, a;
};
typedef f32 Mtx34[3][4];
struct GSmtx {
    Mtx34 m;
};

struct GsVec2 {
    f32 v[2];
};

struct tagGsFilePrimObjectEntry {
    u8 unk0[0x6D];
    u8 hasRot;
    u8 hasAxisB;
    u8 hasAxisA;
    f32 pos[3];
    u8 unk7C[0x94 - 0x7C];
    f32 axisB[3];
    f32 axisA[3];
    f32 angleB;
    f32 angleA;
};

struct GsVec3 {
    f32 x, y, z;
};

enum GsKeyTransform {
    GS_KEY_SCALE,
    GS_KEY_TRANS,
    GS_KEY_PIVOT,
    GS_KEY_ROT,
    GS_KEY_TRANSFORM_MAX
};

struct tagGsFilePrimKeyFrame {
    u8 unk0[4];
    u32 time;
    u8 unk8[8];
    GsVec3 transform[GS_KEY_TRANSFORM_MAX];
    u8 color[4];
    f32 radius[2];
    u8 unk4C[8];
    f32 showAngle[2];
    f32 texScale[4][2];
    f32 texOffset[4][2];
    u8 texColor[4][4];
    u8 texColorLow[4][4];
    u8 nTransform[GS_KEY_TRANSFORM_MAX][3];
    u8 nColor[4];
    u8 nRadius[2];
    u8 unkCE[2];
    u8 nShowAngle[2];
    u8 nTexScale[4][2];
    u8 nTexOffset[4][2];
    u8 nTexColor[4][4];
    u8 nTexColorLow[4][4];
    u8 unk102[2];
    const f32* cTransform[GS_KEY_TRANSFORM_MAX][3];
    const f32* cColor[4];
    const f32* cRadius[2];
    const f32* unk14C[2];
    const f32* cShowAngle[2];
    const f32* cTexScale[4][2];
    const f32* cTexOffset[4][2];
    const f32* cTexColor[4][4];
    const f32* cTexColorLow[4][4];
    u16 nDeformU;
    u16 nDeformV;
    const f32* deformU;
    const f32* deformV;
    u16 nTwist;
    u8 unk22A[2];
    const f32* twist;
    u8 unk230[0xC];
    u8 gradKind;
    u8 unk23D[3];
    u16 nGrad0;
    u16 nGrad1;
    const tagGScol4ub* grad0;
    const tagGScol4ub* grad1;
};

struct GsKeyHeader {
    u8 unk0[6];
    u16 count;
    u8 unk8[0x14];
    u8 texFlag[4];
    u8 unk20[0x18];
    f32 rangeTransform[GS_KEY_TRANSFORM_MAX];
    f32 rangeRadius;
    f32 rangeShowAngle;
    f32 rangeTexOffset;
    f32 rangeTexScale;
};

class GsKeyObject {
public:
    inline void GetKeyVector(GsVec3* out, GsKeyTransform kind, const tagGsFilePrimKeyFrame* a,
                             const tagGsFilePrimKeyFrame* b, f32 t, f32 it) const;
    bool GetShapeMatrix(GSmtx* scaleMtx, GSmtx* mtx, const tagGsFilePrimObjectEntry* entry, u8 count,
                        const u8* order, const tagGsFilePrimKeyFrame* a, const tagGsFilePrimKeyFrame* b,
                        f32 t) const;
    bool GetGradationParameter(u8* kind, tagGScol4ub* out, const tagGsFilePrimKeyFrame* a,
                               const tagGsFilePrimKeyFrame* b, f32 t) const;
    bool GetTwistParameter(f32* out, const tagGsFilePrimKeyFrame* a, const tagGsFilePrimKeyFrame* b, f32 t) const;
    bool GetDeformParameterV(f32* out, const tagGsFilePrimKeyFrame* a, const tagGsFilePrimKeyFrame* b,
                             f32 t) const;
    bool GetDeformParameterU(f32* out, const tagGsFilePrimKeyFrame* a, const tagGsFilePrimKeyFrame* b,
                             f32 t) const;
    bool GetLinearParameterV(f32* out, const tagGsFilePrimKeyFrame* a);
    bool GetLinearParameterU(f32* out, const tagGsFilePrimKeyFrame* a);
    tagGScol4ub GetTextureColorLow(const tagGsFilePrimKeyFrame* a, const tagGsFilePrimKeyFrame* b, f32 t,
                                   u32 idx) const;
    tagGScol4ub GetTextureColor(const tagGsFilePrimKeyFrame* a, const tagGsFilePrimKeyFrame* b, f32 t,
                                u32 idx) const;
    GsVec2 GetTextureOffset(const tagGsFilePrimKeyFrame* a, const tagGsFilePrimKeyFrame* b, f32 t, u32 idx) const;
    GsVec2 GetTextureScale(const tagGsFilePrimKeyFrame* a, const tagGsFilePrimKeyFrame* b, f32 t, u32 idx) const;
    bool GetShapeShowAngle(f32* o0, f32* o1, const tagGsFilePrimKeyFrame* a, const tagGsFilePrimKeyFrame* b,
                           f32 t) const;
    inline void InterpolateRadius(f32* o0, f32* o1, const tagGsFilePrimKeyFrame* a, const tagGsFilePrimKeyFrame* b,
                                  f32 t, f32 it) const;
    bool GetShapeRadius(f32* o0, f32* o1, const tagGsFilePrimKeyFrame* a, const tagGsFilePrimKeyFrame* b,
                        f32 t) const;
    f32 GetShapeColorAlpha(const tagGsFilePrimKeyFrame* a, const tagGsFilePrimKeyFrame* b, f32 t) const;
    tagGScol4ub GetShapeColor(const tagGsFilePrimKeyFrame* a, const tagGsFilePrimKeyFrame* b, f32 t) const;
    bool GetFrameInterval(u32 frame, tagGsFilePrimKeyFrame*& a, tagGsFilePrimKeyFrame*& b, f32& t);

    GsKeyHeader* header;
    tagGsFilePrimKeyFrame** frames;
};

extern "C" {
extern GSmtx mtxIdent;
void* memcpy(void* dst, const void* src, u32 n);
#ifndef __MWERKS__
#define __memcpy memcpy
#endif
void PSMTXConcat(const f32 a[3][4], const f32 b[3][4], f32 ab[3][4]);
void PSMTXRotAxisRad(f32 m[3][4], const f32* axis, f32 rad);
void PSMTXRotRad(f32 m[3][4], char axis, f32 rad);
void PSMTXScale(f32 m[3][4], f32 x, f32 y, f32 z);
void PSMTXScaleApply(const f32 src[3][4], f32 dst[3][4], f32 x, f32 y, f32 z);
void PSMTXTransApply(const f32 src[3][4], f32 dst[3][4], f32 x, f32 y, f32 z);
}

#ifndef __MWERKS__
static
#endif
inline double fabs(double x) {
    return __fabs(x);
}

static inline f32 bezier(const f32* pts, u8 count, f32 t) {
    s32 n = (count - 1) / 3 + 1;
    s32 k;
    for (k = 0; k < n; k++) {
        if (t < pts[k * 6])
            break;
    }
    if (k == 0)
        return pts[1];
    if (k == n)
        return pts[(n - 1) * 6 + 1];
    const f32* seg = pts + (k - 1) * 6;
    f32 u2;
    f32 iu;
    f32 iu2;
    f32 u;
    u = (t - pts[(k - 1) * 6]) / (pts[k * 6] - pts[(k - 1) * 6]);
    iu = 1.0f - u;
    iu2 = iu * iu;
    u2 = u * u;
    return seg[7] * (u2 * u) + (seg[5] * (3.0f * u2 * iu) + (seg[1] * (iu2 * iu) + seg[3] * (3.0f * u * iu2)));
}

static inline f32 bezierPts(const f32* pts, u8 count, f32 t) {
    s32 n = (count - 1) / 3 + 1;
    s32 k;
    for (k = 0; k < n; k++) {
        if (t < pts[k * 6])
            break;
    }
    if (k == 0)
        return pts[1];
    if (k == n)
        return pts[(n - 1) * 6 + 1];
    f32 u2;
    f32 iu;
    f32 iu2;
    f32 u;
    u = (t - pts[(k - 1) * 6]) / (pts[k * 6] - pts[(k - 1) * 6]);
    iu = 1.0f - u;
    u2 = u * u;
    iu2 = iu * iu;
    f32 a0 = pts[(k - 1) * 6 + 1];
    f32 a1 = pts[(k - 1) * 6 + 3];
    f32 a2 = pts[(k - 1) * 6 + 5];
    f32 a3 = pts[(k - 1) * 6 + 7];
    return a0 * (iu2 * iu) + a1 * (3.0f * u * iu2) + a2 * (3.0f * u2 * iu) + a3 * (u2 * u);
}

inline void GsKeyObject::GetKeyVector(GsVec3* out, GsKeyTransform kind, const tagGsFilePrimKeyFrame* a,
                                      const tagGsFilePrimKeyFrame* b, f32 t, f32 it) const {
    for (s32 i = 0; i < 3; i++) {
        if (a->nTransform[kind][i] != 0) {
            ((f32*)out)[i] = header->rangeTransform[kind] * bezier(a->cTransform[kind][i], a->nTransform[kind][i], t);
        } else {
            ((f32*)out)[i] = it * ((const f32*)&a->transform[kind])[i] + t * ((const f32*)&b->transform[kind])[i];
        }
    }
}

bool GsKeyObject::GetShapeMatrix(GSmtx* scaleMtx, GSmtx* mtx, const tagGsFilePrimObjectEntry* entry, u8 count,
                                 const u8* order, const tagGsFilePrimKeyFrame* a,
                                 const tagGsFilePrimKeyFrame* b, f32 t) const {
    GsVec3 axA;
    GsVec3 axB;
    GsVec3 scale;
    GsVec3 trans;
    GsVec3 pivot;
    GsVec3 rot;
    GSmtx rX;
    GSmtx rY;
    GSmtx rZ;
    GSmtx rA;
    GSmtx rB;
    f32 rx;
    f32 sy;
    f32 sz;
    f32 tx;
    f32 ty;
    f32 tz;
    f32 px;
    f32 py;
    f32 pz;
    f32 ry;
    f32 rz;
    f32 npx;
    f32 npy;
    f32 npz;
    f32 rrx;
    f32 rry;
    f32 rrz;
    f32 sx;
    f32 it = 1.0f - t;

    GetKeyVector(&scale, GS_KEY_SCALE, a, b, t, it);
    sx = scale.x;
    sy = scale.y;
    sz = scale.z;
    GetKeyVector(&trans, GS_KEY_TRANS, a, b, t, it);
    tx = trans.x;
    ty = trans.y;
    tz = trans.z;
    GetKeyVector(&pivot, GS_KEY_PIVOT, a, b, t, it);
    px = pivot.x;
    py = pivot.y;
    pz = pivot.z;
    GetKeyVector(&rot, GS_KEY_ROT, a, b, t, it);
    rx = rot.x;
    ry = rot.y;
    rz = rot.z;
    npx = -px;
    npy = -py;
    npz = -pz;
    u8 identityScale = 1;

    memcpy(mtx, &mtxIdent, 0x30);
    rrx = 0.017453292f * rx;
    rry = 0.017453292f * ry;
    rrz = 0.017453292f * rz;
    for (int n = 0; n < count; n++, order++) {
        switch (*order) {
        case 4:
            if (n != 0) {
                if ((f32)fabs(sx - 1.0f) > 0.00001f || (f32)fabs(sy - 1.0f) > 0.00001f ||
                    (f32)fabs(sz - 1.0f) > 0.00001f) {
                    PSMTXTransApply(mtx->m, mtx->m, npx, npy, npz);
                    PSMTXScaleApply(mtx->m, mtx->m, sx, sy, sz);
                    PSMTXTransApply(mtx->m, mtx->m, px, py, pz);
                    identityScale = 0;
                }
            }
            break;
        case 0:
            PSMTXTransApply(mtx->m, mtx->m, tx, ty, tz);
            break;
        case 1:
            if ((f32)fabs(rx) > 0.00001f) {
                PSMTXTransApply(mtx->m, mtx->m, npx, npy, npz);
                PSMTXRotRad(rX.m, 'X', rrx);
                PSMTXConcat(rX.m, mtx->m, mtx->m);
                PSMTXTransApply(mtx->m, mtx->m, px, py, pz);
            }
            break;
        case 2:
            if ((f32)fabs(ry) > 0.00001f) {
                PSMTXTransApply(mtx->m, mtx->m, npx, npy, npz);
                PSMTXRotRad(rY.m, 'Y', rry);
                PSMTXConcat(rY.m, mtx->m, mtx->m);
                PSMTXTransApply(mtx->m, mtx->m, px, py, pz);
            }
            break;
        case 3:
            if ((f32)fabs(rz) > 0.00001f) {
                PSMTXTransApply(mtx->m, mtx->m, npx, npy, npz);
                PSMTXRotRad(rZ.m, 'Z', rrz);
                PSMTXConcat(rZ.m, mtx->m, mtx->m);
                PSMTXTransApply(mtx->m, mtx->m, px, py, pz);
            }
            break;
        }
    }
    if (identityScale == 1) {
        PSMTXScale(scaleMtx->m, sx, sz, sy);
    } else {
        memcpy(scaleMtx, &mtxIdent, 0x30);
    }
    if (entry->hasRot != 0) {
        if (entry->hasAxisA != 0) {
            axA.x = entry->axisA[0];
            axA.y = entry->axisA[1];
            axA.z = entry->axisA[2];
            PSMTXRotAxisRad(rA.m, &axA.x, entry->angleA);
            PSMTXConcat(rA.m, scaleMtx->m, scaleMtx->m);
        }
        if (entry->hasAxisB != 0) {
            axB.x = entry->axisB[0];
            axB.y = entry->axisB[1];
            axB.z = entry->axisB[2];
            PSMTXRotAxisRad(rB.m, &axB.x, entry->angleB);
            PSMTXConcat(rB.m, scaleMtx->m, scaleMtx->m);
        }
        PSMTXTransApply(scaleMtx->m, scaleMtx->m, entry->pos[0], entry->pos[1], entry->pos[2]);
    }
    return true;
}

bool GsKeyObject::GetGradationParameter(u8* kind, tagGScol4ub* out, const tagGsFilePrimKeyFrame* a,
                                        const tagGsFilePrimKeyFrame* b, f32 t) const {
    const tagGScol4ub* ga;
    const tagGScol4ub* gb;
    u32 n;
    __memcpy(kind, &a->gradKind, sizeof(a->gradKind));
    if (a->gradKind == 0) {
        ga = a->grad0;
        gb = b->grad0;
        n = a->nGrad0;
    } else {
        ga = a->grad1;
        gb = b->grad1;
        n = a->nGrad1;
    }
    f32 it = 1.0f - t;
    for (u32 i = 0; i < n; i++) {
        out[i].r = (s8)(it * (f32)ga[i].r + t * (f32)gb[i].r);
        out[i].g = (s8)(it * (f32)ga[i].g + t * (f32)gb[i].g);
        out[i].b = (s8)(it * (f32)ga[i].b + t * (f32)gb[i].b);
        out[i].a = (s8)(it * (f32)ga[i].a + t * (f32)gb[i].a);
    }
    return true;
}

bool GsKeyObject::GetTwistParameter(f32* out, const tagGsFilePrimKeyFrame* a, const tagGsFilePrimKeyFrame* b,
                                    f32 t) const {
    const f32* values[2];
    values[0] = a->twist;
    values[1] = b->twist;
    for (u32 i = 0, count = a->nTwist; i < count; i++) {
        out[i] = (1.0f - t) * values[0][i] + t * values[1][i];
    }
    return true;
}

bool GsKeyObject::GetDeformParameterV(f32* out, const tagGsFilePrimKeyFrame* a, const tagGsFilePrimKeyFrame* b,
                                      f32 t) const {
    const f32* values[2];
    values[0] = a->deformV;
    values[1] = b->deformV;
    for (u32 i = 0, count = a->nDeformV; i < count; i++) {
        out[i] = (1.0f - t) * values[0][i] + t * values[1][i];
    }
    return true;
}

bool GsKeyObject::GetDeformParameterU(f32* out, const tagGsFilePrimKeyFrame* a, const tagGsFilePrimKeyFrame* b,
                                      f32 t) const {
    const f32* values[2];
    values[0] = a->deformU;
    values[1] = b->deformU;
    for (u32 i = 0, count = a->nDeformU; i < count; i++) {
        out[i] = (1.0f - t) * values[0][i] + t * values[1][i];
    }
    return true;
}

bool GsKeyObject::GetLinearParameterV(f32* out, const tagGsFilePrimKeyFrame* a) {
    u32 i;
    u32 n = a->nDeformV;
    f32 last = n - 1;
    for (i = 0; i < n; i++) {
        out[i] = (f32)i / last;
    }
    return true;
}

bool GsKeyObject::GetLinearParameterU(f32* out, const tagGsFilePrimKeyFrame* a) {
    u32 i;
    u32 n = a->nDeformU;
    f32 last = n - 1;
    for (i = 0; i < n; i++) {
        out[i] = (f32)i / last;
    }
    return true;
}

tagGScol4ub GsKeyObject::GetTextureColorLow(const tagGsFilePrimKeyFrame* a, const tagGsFilePrimKeyFrame* b,
                                            f32 t, u32 idx) const {
    tagGScol4ub col;
    f32 v[4];
    if (header->texFlag[idx] == 0) {
        col.r = frames[0]->texColorLow[idx][0];
        col.g = frames[0]->texColorLow[idx][1];
        col.b = frames[0]->texColorLow[idx][2];
        col.a = frames[0]->texColorLow[idx][3];
        return col;
    }
    const u8* av = a->texColorLow[idx];
    const u8* bv = b->texColorLow[idx];
    f32 it = 1.0f - t;
    for (int i = 0; i < 4; i++) {
        if (a->nTexColorLow[idx][i] != 0) {
            v[i] = 255.0f * bezier(a->cTexColorLow[idx][i], a->nTexColorLow[idx][i], t);
            if (v[i] < 0.0f) {
                v[i] = 0.0f;
            } else if (v[i] > 255.0f) {
                v[i] = 255.0f;
            }
        } else {
            v[i] = GC_FUSED(it, (f32)av[i]) + t * (f32)bv[i];
        }
    }
    col.r = (u8)v[0];
    col.g = (u8)v[1];
    col.b = (u8)v[2];
    col.a = (u8)v[3];
    return col;
}

tagGScol4ub GsKeyObject::GetTextureColor(const tagGsFilePrimKeyFrame* a, const tagGsFilePrimKeyFrame* b, f32 t,
                                         u32 idx) const {
    tagGScol4ub col;
    f32 v[4];
    if (header->texFlag[idx] == 0) {
        col.r = frames[0]->texColor[idx][0];
        col.g = frames[0]->texColor[idx][1];
        col.b = frames[0]->texColor[idx][2];
        col.a = frames[0]->texColor[idx][3];
        return col;
    }
    const u8* av = a->texColor[idx];
    const u8* bv = b->texColor[idx];
    f32 it = 1.0f - t;
    for (int i = 0; i < 4; i++) {
        if (a->nTexColor[idx][i] != 0) {
            v[i] = 255.0f * bezier(a->cTexColor[idx][i], a->nTexColor[idx][i], t);
            if (v[i] < 0.0f) {
                v[i] = 0.0f;
            } else if (v[i] > 255.0f) {
                v[i] = 255.0f;
            }
        } else {
            v[i] = GC_FUSED(it, (f32)av[i]) + t * (f32)bv[i];
        }
    }
    col.r = (u8)v[0];
    col.g = (u8)v[1];
    col.b = (u8)v[2];
    col.a = (u8)v[3];
    return col;
}

GsVec2 GsKeyObject::GetTextureOffset(const tagGsFilePrimKeyFrame* a, const tagGsFilePrimKeyFrame* b, f32 t,
                                   u32 idx) const {
    GsVec2 r;
    f32* v = r.v;
    const f32* av = a->texOffset[idx];
    const f32* bv = b->texOffset[idx];
    f32 it = 1.0f - t;
    for (int i = 0; i < 2; i++) {
        if (a->nTexOffset[idx][i] != 0) {
            v[i] = header->rangeTexOffset * bezier(a->cTexOffset[idx][i], a->nTexOffset[idx][i], t);
        } else {
            v[i] = GC_FUSED(it, av[i]) + t * bv[i];
        }
    }
    return r;
}

GsVec2 GsKeyObject::GetTextureScale(const tagGsFilePrimKeyFrame* a, const tagGsFilePrimKeyFrame* b, f32 t,
                                  u32 idx) const {
    GsVec2 r;
    f32* v = r.v;
    const f32* av = a->texScale[idx];
    const f32* bv = b->texScale[idx];
    f32 it = 1.0f - t;
    for (int i = 0; i < 2; i++) {
        if (a->nTexScale[idx][i] != 0) {
            v[i] = header->rangeTexScale * bezier(a->cTexScale[idx][i], a->nTexScale[idx][i], t);
        } else {
            v[i] = GC_FUSED(it, av[i]) + t * bv[i];
        }
    }
    return r;
}

inline void GsKeyObject::InterpolateRadius(f32* o0, f32* o1, const tagGsFilePrimKeyFrame* a,
                                           const tagGsFilePrimKeyFrame* b, f32 t, f32 it) const {
    f32* dst[2] = {o0, o1};
    for (int i = 0; i < 2; i++) {
        if (a->nRadius[i] != 0) {
            *dst[i] = header->rangeRadius * bezier(a->cRadius[i], a->nRadius[i], t);
            if (*dst[i] < 0.0f) {
                *dst[i] = 0.0f;
            }
        } else {
            *dst[i] = GC_FUSED(a->radius[i], it) + b->radius[i] * t;
        }
    }
}

bool GsKeyObject::GetShapeShowAngle(f32* o0, f32* o1, const tagGsFilePrimKeyFrame* a,
                                    const tagGsFilePrimKeyFrame* b, f32 t) const {
    f32* dst[2] = {o0, o1};
    f32 it = 1.0f - t;
    for (int i = 0; i < 2; i++) {
        if (a->nShowAngle[i] != 0) {
            *dst[i] = header->rangeShowAngle * bezier(a->cShowAngle[i], a->nShowAngle[i], t);
        } else {
            *dst[i] = GC_FUSED(a->showAngle[i], it) + b->showAngle[i] * t;
        }
    }
    return true;
}

bool GsKeyObject::GetShapeRadius(f32* o0, f32* o1, const tagGsFilePrimKeyFrame* a,
                                 const tagGsFilePrimKeyFrame* b, f32 t) const {
    InterpolateRadius(o0, o1, a, b, t, 1.0f - t);
    return true;
}

f32 GsKeyObject::GetShapeColorAlpha(const tagGsFilePrimKeyFrame* a, const tagGsFilePrimKeyFrame* b, f32 t) const {
    f32 v;
    f32 it = 1.0f - t;
    if (a->nColor[3] != 0) {
        v = 255.0f * bezierPts(a->cColor[3], a->nColor[3], t);
        if (v < 0.0f) {
            v = 0.0f;
        } else if (v > 255.0f) {
            v = 255.0f;
        }
    } else {
        v = it * (f32)a->color[3] + t * (f32)b->color[3];
    }
    return v / 255.0f;
}

tagGScol4ub GsKeyObject::GetShapeColor(const tagGsFilePrimKeyFrame* a, const tagGsFilePrimKeyFrame* b, f32 t) const {
    tagGScol4ub col;
    f32 v[4];
    const u8* av = a->color;
    const u8* bv = b->color;
    f32 it = 1.0f - t;
    for (int i = 0; i < 4; i++) {
        if (a->nColor[i] != 0) {
            v[i] = 255.0f * bezier(a->cColor[i], a->nColor[i], t);
            if (v[i] < 0.0f) {
                v[i] = 0.0f;
            } else if (v[i] > 255.0f) {
                v[i] = 255.0f;
            }
        } else {
            v[i] = GC_FUSED(it, (f32)av[i]) + t * (f32)bv[i];
        }
    }
    col.r = (u8)v[0];
    col.g = (u8)v[1];
    col.b = (u8)v[2];
    col.a = (u8)v[3];
    return col;
}

bool GsKeyObject::GetFrameInterval(u32 frame, tagGsFilePrimKeyFrame*& a, tagGsFilePrimKeyFrame*& b, f32& t) {
    for (u32 i = 0; i < header->count; i++) {
        if (frame <= frames[i]->time) {
            u32 prev = i;
            if (i != 0) {
                prev = i - 1;
            }
            a = frames[prev];
            b = frames[i];
            if (i != prev) {
                t = (f32)(frame - a->time) / (f32)(b->time - a->time);
            } else {
                t = 0.0f;
            }
            return true;
        }
    }
    return false;
}
