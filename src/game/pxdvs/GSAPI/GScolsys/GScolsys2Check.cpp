#include <dolphin/types.h>
#include <game/gcdata.h>

struct Vec3 {
    f32 x, y, z;
};

struct GSvec : Vec3 {
    GSvec();
};

struct GSnorm : Vec3 {};

struct GSmtx {
    f32 m[3][4];
};

extern struct {
    GSvec v[3];
    GSnorm normal;
    u16 id;
} eventTriDummy;
#define EventTri __typeof__(eventTriDummy)

struct CheckTri {
    gc_vec(Vec3) v[3];
    gc_vec(Vec3) normal;
    gc_be16 id;
};

struct CCD_CHECKMDL_HEAD {
    gc_ptr32(CheckTri) tris;
    gc_be32 numTris;
};

struct CheckObj {
    u8 unk0[0x30];
    gc_ptr32(CCD_CHECKMDL_HEAD) mdl;
    u8 unk34[0xc];
};

struct CCDFileHead {
    gc_ptr32(CheckObj) objs;
    gc_be32 numObjs;
};
#ifndef __MWERKS__
static_assert(sizeof(CheckTri) == 0x34, "CheckTri stride in the CCD file");
static_assert(sizeof(CheckObj) == 0x40, "CheckObj stride in the CCD file");
#endif

extern "C" {
f32 PSVECDistance(const Vec3* a, const Vec3* b);
f32 PSVECDotProduct(const Vec3* a, const Vec3* b);
void PSVECSubtract(const Vec3* a, const Vec3* b, Vec3* dst);
void PSMTXMultVec(const GSmtx* m, const Vec3* src, Vec3* dst);
CCDFileHead* GScolsys2GetCCDFileHead(void);
void GScolsys2GetObjEnable(u32 index, bool* enable);
void GScolsys2GetObjMatrix(GSmtx* m, u32 index);
void GScolsys2GetObjRotMatrix(GSmtx* m, u32 index);
bool GScolsys2UtilGetCpPlaneLine(Vec3* cp, f32* t, Vec3* normal, Vec3* tri, Vec3* start, Vec3* end);
bool GScolsy2UtilChkInTri(Vec3* p, Vec3* tri, Vec3* normal);
}

static bool getMdlEventList(GSvec* start, GSvec* end, GSvec* dir, CCD_CHECKMDL_HEAD* mdl, GSmtx* mtx, GSmtx* rot, EventTri* out) {
    Vec3 verts[3];
    Vec3 normal;
    Vec3 cp;
    f32 t;
    CheckTri* cursor;
    u32 i;
    s32 count;

    count = 0;
    cursor = mdl->tris;
    for (i = 0; i < (u32)mdl->numTris && count < 4; i++, cursor++) {
        CheckTri* tri = cursor;
        s32 j;
        s32 k;
        bool hit;

        for (j = 0; j < count; j++) {
            if (out[j].id == tri->id) {
                break;
            }
        }
        if (j < count) {
            continue;
        }
        PSMTXMultVec(rot, GC_VEC3P(Vec3, &tri->normal), &normal);
        if (PSVECDotProduct(&normal, dir) >= 0.0f) {
            continue;
        }
        for (k = 0; k < 3; k++) {
            PSMTXMultVec(mtx, GC_VEC3P(Vec3, &tri->v[k]), &verts[k]);
        }
        if (!GScolsys2UtilGetCpPlaneLine(&cp, &t, &normal, &verts[0], start, end)) {
            hit = false;
        } else if (t < 0.0f || t > 1.0f) {
            hit = false;
        } else if (!GScolsy2UtilChkInTri(&cp, verts, &normal)) {
            hit = false;
        } else {
            hit = true;
        }
        if (!hit) {
            continue;
        }
        u16 id = tri->id;
        for (s32 p = 0; p < 3; p++) static_cast<Vec3&>(out[count].v[p]) = verts[p];
        static_cast<Vec3&>(out[count].normal) = normal;
        out[count].id = id;
        count++;
    }
    return count != 0;
}

static int getEventList(GSvec* start, GSvec* end, EventTri* out) {
    GSmtx mtx;
    Vec3 dir;
    bool enable;
    CheckObj* obj;
    CCD_CHECKMDL_HEAD* mdl;
    CCDFileHead* head;
    EventTri* src;
    u32 i;
    int count = 0;
    int k;
    u32 rf_t;
    EventTri temp[4];
    int j;
    GSmtx rot;
    int n;

    head = GScolsys2GetCCDFileHead();
    PSVECSubtract(end, start, &dir);
    obj = head->objs;
    for (i = 0; i < head->numObjs && count < 4; i++, obj++) {

        GScolsys2GetObjEnable(i, &enable);
        if (!enable) {
            continue;
        }
        mdl = obj->mdl;
        if (mdl == 0) {
            continue;
        }
        GScolsys2GetObjMatrix(&mtx, i);
        GScolsys2GetObjRotMatrix(&rot, i);
        n = getMdlEventList(start, end, (GSvec*)&dir, mdl, &mtx, &rot, temp);
        src = temp;
        for (k = 0; k < n && count < 4; src++, k++) {
            for (j = 0; j < count; j++) {
                rf_t = out[j].id;
                if (rf_t == src->id) {
                    break;
                }
            }
            if (j >= count) {
                out[count++] = *src;
            }
        }
    }
    return count;
}

extern "C" {
int GScolsys2CheckGetEventID(GSvec* start, GSvec* end, EventTri* out) {
    if (GScolsys2GetCCDFileHead() == 0) {
        return 0;
    }
    if (PSVECDistance(end, start) <= 0.0f) {
        return 0;
    }
    return getEventList(start, end, out);
}
}
