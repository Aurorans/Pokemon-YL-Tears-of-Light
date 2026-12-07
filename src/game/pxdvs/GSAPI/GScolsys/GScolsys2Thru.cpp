#include <dolphin/types.h>
#include <game/gcdata.h>

struct Vec3 {
    f32 x, y, z;
};

struct GSvec : Vec3 {
    GSvec();
};

struct GSmtx {
    f32 m[3][4];
};

extern struct {
    GSvec v[3];
    Vec3 normal;
    u16 id;
} eventTriDummy;
#define EventTri __typeof__(eventTriDummy)

struct ThruTri {
    gc_vec(Vec3) v[3];
    gc_vec(Vec3) normal;
    gc_be16 flags;
    gc_be16 id;
};

struct GridCell {
    gc_be32 first;
    gc_be32 count;
};

struct CCD_THRUMDL_HEAD {
    gc_ptr32(ThruTri) tris;
    gc_be32 numTris;
    gc_ptr32(GridCell) cells;
    gc_ptr32(gc_be32) indices;
    gc_be16 cellsX;
    gc_be16 cellsZ;
    gc_bef32 cellWidth;
    gc_bef32 cellDepth;
    gc_bef32 minX;
    gc_bef32 minZ;
};

struct ThruObj {
    u8 unk0[0x2C];
    gc_ptr32(CCD_THRUMDL_HEAD) thru;
    u8 unk30[0xC];
    gc_be16 flags;
    u8 pad3E[2];
};

struct CCDFileHead {
    gc_ptr32(ThruObj) objs;
    gc_be32 numObjs;
};

extern "C" {
f32 PSVECDotProduct(const Vec3* a, const Vec3* b);
f32 PSVECSquareDistance(const Vec3* a, const Vec3* b);
f32 PSVECMag(const Vec3* v);
void PSVECSubtract(const Vec3* a, const Vec3* b, Vec3* dst);
void PSVECScale(const Vec3* src, Vec3* dst, f32 scale);
void PSVECAdd(const Vec3* a, const Vec3* b, Vec3* dst);
void PSMTXMultVec(const GSmtx* m, const Vec3* src, Vec3* dst);
CCDFileHead* GScolsys2GetCCDFileHead(void);
void GScolsys2GetObjEnable(u32 index, bool* enable);
void GScolsys2GetObjMatrix(GSmtx* m, u32 index);
void GScolsys2GetObjRotMatrix(GSmtx* m, u32 index);
bool GScolsys2UtilGetCpPlaneLine(Vec3* cp, f32* t, Vec3* normal, Vec3* tri, Vec3* start, Vec3* end);
f32 GScolsys2UtilGetCpLinePoint(Vec3* out, Vec3* start, Vec3* end, Vec3* point);
f32 GScolsy2UtilGetSidePlanePoint(Vec3* normal, Vec3* verts, Vec3* point);
void GScolsy2UtilGetCpPlanePoint(Vec3* out, Vec3* normal, Vec3* verts, Vec3* point);
bool GScolsy2UtilChkInTri(Vec3* p, Vec3* tri, Vec3* normal);
}

static inline bool chkFace(Vec3* verts, Vec3* normal, Vec3* pos, f32 radiusSq) {
    Vec3 cp;

    if (GScolsy2UtilGetSidePlanePoint(normal, verts, pos) < 0.0f) {
        return false;
    }
    GScolsy2UtilGetCpPlanePoint(&cp, normal, verts, pos);
    if (PSVECSquareDistance(&cp, pos) >= radiusSq) {
        return false;
    }
    if (!GScolsy2UtilChkInTri(&cp, verts, normal)) {
        return false;
    }
    return true;
}

static inline bool chkEdges(ThruTri* tri, Vec3* verts, Vec3* normal, Vec3* pos, f32 radiusSq) {
    u16 mask[3] = {1, 2, 4};
    u16 flags;
    s32 j;
    Vec3 cp;

    flags = tri->flags;
    if (GScolsy2UtilGetSidePlanePoint(normal, verts, pos) < 0.0f) {
        return false;
    }
    for (j = 0; j < 3; j++) {
        if (flags & mask[j]) {
            s32 next = j + 1;
            f32 d;
            if (next >= 3) {
                next = 0;
            }
            d = GScolsys2UtilGetCpLinePoint(&cp, &verts[j], &verts[next], pos);
            if (!(d < 0.0f) && !(d > 1.0f) && PSVECSquareDistance(&cp, pos) < radiusSq) {
                return true;
            }
        }
    }
    return false;
}

static inline bool chkVerts(ThruTri* tri, Vec3* verts, Vec3* normal, Vec3* pos, f32 radiusSq) {
    u16 mask[3] = {1, 2, 4};
    u16 flags;
    s32 j;

    flags = tri->flags;
    if (GScolsy2UtilGetSidePlanePoint(normal, verts, pos) < 0.0f) {
        return false;
    }
    for (j = 0; j < 3; j++) {
        s32 other = j + 2;
        if (other >= 3) {
            other -= 3;
        }
        if ((flags & mask[j]) && (flags & mask[other]) && PSVECSquareDistance(&verts[j], pos) < radiusSq) {
            return true;
        }
    }
    return false;
}

static inline void copyEvent(EventTri* dst, EventTri* src) {
    dst->v[0].x = src->v[0].x; dst->v[0].y = src->v[0].y; dst->v[0].z = src->v[0].z;
    dst->v[1].x = src->v[1].x; dst->v[1].y = src->v[1].y; dst->v[1].z = src->v[1].z;
    dst->v[2].x = src->v[2].x; dst->v[2].y = src->v[2].y; dst->v[2].z = src->v[2].z;
    dst->normal = src->normal;
    dst->id = src->id;
}

static int getMdlEventListPass(GSvec* start, GSvec* end, CCD_THRUMDL_HEAD* head, GSmtx* mtx, GSmtx* rot,
                               EventTri* out) {
    f32 t;
    Vec3 normal;
    Vec3 dir;
    Vec3 cp;
    Vec3 verts[3];
    ThruTri* cursor;
    u32 i;
    s32 count;

    count = 0;
    PSVECSubtract(end, start, &dir);
    cursor = head->tris;
    for (i = 0; i < (u32)head->numTris && count < 4; i++, cursor++) {
        ThruTri* tri = cursor;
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
        if (PSVECDotProduct(&normal, &dir) >= 0.0f) {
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
    return count;
}

static inline int getFixedMdlEventListPass(GSvec* start, GSvec* end, CCD_THRUMDL_HEAD* mdl, EventTri* temp) {
    EventTri* top;
    EventTri* cur;
    ThruTri* tri;
    u32 m;
    int n;
    Vec3 cp;
    f32 t;
    Vec3 dir;
    int j;
    Vec3* normal;

    n = 0;
    PSVECSubtract(end, start, &dir);
    tri = mdl->tris;
    top = temp;
    cur = top;
    m = 0;
    for (; m < mdl->numTris && n < 4; m++, tri++) {
        for (j = 0; j < n; j++) {
            if (tri->id == top[j].id) {
                break;
            }
        }
        if (j < n) {
            continue;
        }
        if (PSVECDotProduct(GC_VEC3P(Vec3, &tri->normal), &dir) >= 0.0f) {
            continue;
        }
        normal = GC_VEC3P(Vec3, &tri->normal);
        bool hit;
        if (!GScolsys2UtilGetCpPlaneLine(&cp, &t, normal, GC_VEC3AP(Vec3, tri->v, 3), start, end)) {
            hit = false;
        } else if (t < 0.0f || t > 1.0f) {
            hit = false;
        } else if (!GScolsy2UtilChkInTri(&cp, GC_VEC3AP(Vec3, tri->v, 3), normal)) {
            hit = false;
        } else {
            hit = true;
        }
        if (hit) {
            u16 id = tri->id;
            n++;
            cur->v[0].x = tri->v[0].x; cur->v[0].y = tri->v[0].y; cur->v[0].z = tri->v[0].z;
            cur->v[1].x = tri->v[1].x; cur->v[1].y = tri->v[1].y; cur->v[1].z = tri->v[1].z;
            cur->v[2].x = tri->v[2].x; cur->v[2].y = tri->v[2].y; cur->v[2].z = tri->v[2].z;
            GC_VEC3(cur->normal, tri->normal);
            cur->id = id;
            cur++;
        }
    }
    return n;
}

extern "C" {
int GScolsys2ThruPassEventID(GSvec* start, GSvec* end, EventTri* out) {
    ThruObj* obj;
    CCD_THRUMDL_HEAD* mdl;
    int count = 0;
    CCDFileHead* head;
    u32 i;
    EventTri temp[4];
    bool enable;
    GSmtx mtx;
    GSmtx rot;

    head = GScolsys2GetCCDFileHead();
    if (head == 0) {
        return 0;
    }
    obj = head->objs;
    for (i = 0; i < head->numObjs && count < 4; i++, obj++) {
        EventTri* src;
        int n;
        int k;

        GScolsys2GetObjEnable(i, &enable);
        if (!enable) {
            continue;
        }
        mdl = obj->thru;
        if (mdl == 0) {
            continue;
        }
        if (obj->flags & 1) {
            GScolsys2GetObjMatrix(&mtx, i);
            GScolsys2GetObjRotMatrix(&rot, i);
            n = getMdlEventListPass(start, end, mdl, &mtx, &rot, temp);
        } else {
            n = getFixedMdlEventListPass(start, end, mdl, temp);
        }
        src = temp;
        for (k = 0; k < n && count < 4; src++, k++) {
            int j;
            for (j = 0; j < count; j++) {
                u32 rf_t = out[j].id;
                if (rf_t == src->id) {
                    break;
                }
            }
            if (j >= count) {
                copyEvent(&out[count++], src);
            }
        }
    }
    return count;
}
}

static inline void getThruCellBounds(GSvec* pos, f32 radius, CCD_THRUMDL_HEAD* head, s32* x0, s32* z0, s32* x1, s32* z1) {
    Vec3 minimum, maximum;
    minimum.x = pos->x - radius;
    minimum.z = pos->z - radius;
    maximum.x = pos->x + radius;
    maximum.z = pos->z + radius;
    (*x0) = (s32)((minimum.x - head->minX) / head->cellWidth);

    if ((*x0) < 0) {
        (*x0) = 0;
    }
    (*z0) = (s32)((minimum.z - head->minZ) / head->cellDepth);

    if ((*z0) < 0) {
        (*z0) = 0;
    }
    (*x1) = (s32)((maximum.x - head->minX) / head->cellWidth);

    if ((*x1) > head->cellsX - 1) {
        (*x1) = head->cellsX - 1;
    }
    (*z1) = (s32)((maximum.z - head->minZ) / head->cellDepth);

    if ((*z1) > head->cellsZ - 1) {
        (*z1) = head->cellsZ - 1;
    }
}

static int getFixedMdlEventList(GSvec* pos, GSvec* dir, f32 radius, CCD_THRUMDL_HEAD* head, EventTri* out) {
    ThruTri* tri;
    u32 t;
    GridCell* cell;
    gc_be32* index;
    s32 gx;
    s32 x0;
    s32 z0;
    s32 x1;
    s32 z1;
    s32 count;
    s32 gz;
    f32 radiusSq;

    count = 0;
    getThruCellBounds(pos, radius, head, &x0, &z0, &x1, &z1);
    radiusSq = radius * radius;
    for (gz = z0; gz <= z1 && count < 4; gz++) {
        cell = head->cells;
        cell += x0 + gz * head->cellsX;

        for (gx = x0; gx <= x1 && count < 4; gx++, cell++) {
            index = head->indices;
            index += cell->first;

            for (t = 0; t < (u32)cell->count && count < 4; t++, index++) {
                tri = head->tris;
                tri += *index;

                {
                    s32 j;

                    for (j = 0; j < count; j++) {
                        if (out[j].id == tri->id) {
                            break;
                        }
                    }
                    if (j < count) {
                        continue;
                    }
                }
                if (PSVECDotProduct(GC_VEC3P(Vec3, &tri->normal), dir) >= 0.0f) {
                    continue;
                }
                if (!chkFace(GC_VEC3AP(Vec3, tri->v, 3), GC_VEC3P(Vec3, &tri->normal), pos, radiusSq)) continue;
                u16 id = tri->id;
                GC_VEC3(static_cast<Vec3&>(out[count].v[0]), tri->v[0]);
                GC_VEC3(static_cast<Vec3&>(out[count].v[1]), tri->v[1]);
                GC_VEC3(static_cast<Vec3&>(out[count].v[2]), tri->v[2]);
                GC_VEC3(static_cast<Vec3&>(out[count].normal), tri->normal);
                out[count].id = id;
                count++;
            }
        }
    }
    for (gz = z0; gz <= z1 && count < 4; gz++) {
        cell = head->cells;
        cell += x0 + gz * head->cellsX;

        for (gx = x0; gx <= x1 && count < 4; gx++, cell++) {
            index = head->indices;
            index += cell->first;

            for (t = 0; t < (u32)cell->count && count < 4; t++, index++) {
                tri = head->tris;
                tri += *index;
                u16 flags = tri->flags;

                if (!(flags & 7)) {
                    continue;
                }

                {
                    s32 j;

                    for (j = 0; j < count; j++) {
                        if (out[j].id == tri->id) {
                            break;
                        }
                    }
                    if (j < count) {
                        continue;
                    }
                }
                if (PSVECDotProduct(GC_VEC3P(Vec3, &tri->normal), dir) >= 0.0f) {
                    continue;
                }
                if (!chkEdges(tri, GC_VEC3AP(Vec3, tri->v, 3), GC_VEC3P(Vec3, &tri->normal), pos, radiusSq)) continue;
                u16 id = tri->id;
                GC_VEC3(static_cast<Vec3&>(out[count].v[0]), tri->v[0]);
                GC_VEC3(static_cast<Vec3&>(out[count].v[1]), tri->v[1]);
                GC_VEC3(static_cast<Vec3&>(out[count].v[2]), tri->v[2]);
                GC_VEC3(static_cast<Vec3&>(out[count].normal), tri->normal);
                out[count].id = id;
                count++;
            }
        }
    }
    for (gz = z0; gz <= z1 && count < 4; gz++) {
        cell = head->cells;
        cell += x0 + gz * head->cellsX;

        for (gx = x0; gx <= x1 && count < 4; gx++, cell++) {
            index = head->indices;
            index += cell->first;

            for (t = 0; t < (u32)cell->count && count < 4; t++, index++) {
                tri = head->tris;
                tri += *index;
                u16 flags = tri->flags;

                if (!(flags & 7)) {
                    continue;
                }

                {
                    s32 j;

                    for (j = 0; j < count; j++) {
                        if (out[j].id == tri->id) {
                            break;
                        }
                    }
                    if (j < count) {
                        continue;
                    }
                }
                if (PSVECDotProduct(GC_VEC3P(Vec3, &tri->normal), dir) >= 0.0f) {
                    continue;
                }
                if (!chkVerts(tri, GC_VEC3AP(Vec3, tri->v, 3), GC_VEC3P(Vec3, &tri->normal), pos, radiusSq)) continue;
                u16 id = tri->id;
                GC_VEC3(static_cast<Vec3&>(out[count].v[0]), tri->v[0]);
                GC_VEC3(static_cast<Vec3&>(out[count].v[1]), tri->v[1]);
                GC_VEC3(static_cast<Vec3&>(out[count].v[2]), tri->v[2]);
                GC_VEC3(static_cast<Vec3&>(out[count].normal), tri->normal);
                out[count].id = id;
                count++;
            }
        }
    }
    return count;
}

static int getMdlEventList(GSvec* pos, GSvec* dir, f32 radius, CCD_THRUMDL_HEAD* head, GSmtx* mtx, GSmtx* rot,
                           EventTri* out) {
    Vec3 normal;
    Vec3 verts[3];
    ThruTri* cursor;
    f32 radiusSq = radius * radius;
    s32 count;
    u32 i;

    count = 0;
    cursor = head->tris;
    for (i = 0; i < (u32)head->numTris && count < 4; i++, cursor++) {
        ThruTri* tri = cursor;
        s32 k;

        {
            s32 j;

            for (j = 0; j < count; j++) {
                if (out[j].id == tri->id) {
                    break;
                }
            }
            if (j < count) {
                continue;
            }
        }
        PSMTXMultVec(rot, GC_VEC3P(Vec3, &tri->normal), &normal);
        if (PSVECDotProduct(&normal, dir) >= 0.0f) {
            continue;
        }
        for (k = 0; k < 3; k++) {
            PSMTXMultVec(mtx, GC_VEC3P(Vec3, &tri->v[k]), &verts[k]);
        }
        if (!chkFace(verts, &normal, pos, radiusSq)) continue;
        u16 id = tri->id;
        for (s32 p = 0; p < 3; p++) {
            static_cast<Vec3&>(out[count].v[p]) = verts[p];
        }
        static_cast<Vec3&>(out[count].normal) = normal;
        out[count].id = id;
        count++;
    }
    for (i = 0, cursor = head->tris;
         i < (u32)head->numTris && count < 4;
         i++, cursor++) {
        ThruTri* tri = cursor;
        u16 flags = tri->flags;
        s32 k;

        if (!(flags & 7)) {
            continue;
        }
        {
            s32 j;

            for (j = 0; j < count; j++) {
                if (out[j].id == tri->id) {
                    break;
                }
            }
            if (j < count) {
                continue;
            }
        }
        PSMTXMultVec(rot, GC_VEC3P(Vec3, &tri->normal), &normal);
        if (PSVECDotProduct(&normal, dir) >= 0.0f) {
            continue;
        }
        for (k = 0; k < 3; k++) {
            PSMTXMultVec(mtx, GC_VEC3P(Vec3, &tri->v[k]), &verts[k]);
        }
        if (!chkEdges(tri, verts, &normal, pos, radiusSq)) continue;
        u16 id = tri->id;
        for (s32 p = 0; p < 3; p++) {
            static_cast<Vec3&>(out[count].v[p]) = verts[p];
        }
        static_cast<Vec3&>(out[count].normal) = normal;
        out[count].id = id;
        count++;
    }
    for (i = 0, cursor = head->tris;
         i < (u32)head->numTris && count < 4;
         i++, cursor++) {
        ThruTri* tri = cursor;
        u16 flags = tri->flags;
        s32 k;

        if (!(flags & 7)) {
            continue;
        }
        {
            s32 j;

            for (j = 0; j < count; j++) {
                if (out[j].id == tri->id) {
                    break;
                }
            }
            if (j < count) {
                continue;
            }
        }
        PSMTXMultVec(rot, GC_VEC3P(Vec3, &tri->normal), &normal);
        if (PSVECDotProduct(&normal, dir) >= 0.0f) {
            continue;
        }
        for (k = 0; k < 3; k++) {
            PSMTXMultVec(mtx, GC_VEC3P(Vec3, &tri->v[k]), &verts[k]);
        }
        if (!chkVerts(tri, verts, &normal, pos, radiusSq)) continue;
        u16 id = tri->id;
        for (s32 p = 0; p < 3; p++) {
            static_cast<Vec3&>(out[count].v[p]) = verts[p];
        }
        static_cast<Vec3&>(out[count].normal) = normal;
        out[count].id = id;
        count++;
    }
    return count;
}

static int getEventList(GSvec* pos, GSvec* dir, f32 radius, EventTri* out) {
    CCDFileHead* head;
    ThruObj* obj;
    u32 i;
    int count = 0;
    EventTri temp[4];
    bool enable;
    GSmtx mtx;
    GSmtx rot;

    head = GScolsys2GetCCDFileHead();
    obj = head->objs;
    for (i = 0; i < head->numObjs && count < 4; i++, obj++) {
        CCD_THRUMDL_HEAD* mdl;
        int n;
        int k;

        GScolsys2GetObjEnable(i, &enable);
        if (!enable) {
            continue;
        }
        mdl = obj->thru;
        if (mdl == 0) {
            continue;
        }
        if (obj->flags & 1) {
            GScolsys2GetObjMatrix(&mtx, i);
            GScolsys2GetObjRotMatrix(&rot, i);
            n = getMdlEventList(pos, dir, radius, mdl, &mtx, &rot, temp);
        } else {
            n = getFixedMdlEventList(pos, dir, radius, mdl, temp);
        }
        for (k = 0; k < n && count < 4; k++) {
            int j;
            for (j = 0; j < count; j++) {
                if (out[j].id == temp[k].id) {
                    break;
                }
            }
            if (j >= count) {
                copyEvent(&out[count++], &temp[k]);
            }
        }
    }
    return count;
}

extern "C" {
int GScolsys2ThruGetEventID(GSvec* start, GSvec* end, f32 radius, EventTri* out) {
    EventTri temp[4];
    Vec3 dir;
    f32 t;
    int count = 0;
    int n;
    EventTri* src;
    int k;
    int j;
    f32 mag;
    f32 step;
    Vec3 p;
    f32 t2;

    if (GScolsys2GetCCDFileHead() == 0) {
        return 0;
    }
    PSVECSubtract(end, start, &dir);
    mag = PSVECMag(&dir);
    if (mag <= 0.0f) {
        return 0;
    }
    step = radius / mag;
    if (step > 1.0f) {
        step = 1.0f;
    }
    for (t = 0.0f; t < 1.0f && count < 4; t += step) {
        t2 = t + step;
        if (t2 > 1.0f) {
            t2 = 1.0f;
        }
        PSVECScale(&dir, &p, t2);
        PSVECAdd(&p, start, &p);
        n = getEventList((GSvec*)&p, (GSvec*)&dir, radius, temp);
        src = temp;
        for (k = 0; k < n && count < 4; src++, k++) {
            for (j = 0; j < count; j++) {
                if (src->id == out[j].id) {
                    break;
                }
            }
            if (j >= count) {
                copyEvent(&out[count++], src);
            }
        }
        if (step <= 0.0f) {
            break;
        }
    }
    return count;
}
}
