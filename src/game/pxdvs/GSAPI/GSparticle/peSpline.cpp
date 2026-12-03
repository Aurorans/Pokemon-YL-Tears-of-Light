#ifndef __MWERKS__
#include <game/psq.h>
#endif
#include <dolphin/types.h>
#include <game/gcdata.h>

struct peColorSpline {
    u8 count;
    u8 index;
    u8 pad2[2];
    u8 cur[3];
    u8 pad7;
    gc_bef32 lastT;
    u8 keys[1][4];
};

struct peSpline {
    u8 flags;
    u8 count;
    u8 pad2[2];
    gc_bef32 cur;
    gc_bef32 lastT;
    gc_bef32 data[1];
};

static inline f32 __OSu8tof32(register const u8* arg) {
    register f32 ret;
#ifdef __MWERKS__
    asm { psq_l ret, 0(arg), 1, 2 }
#else
    ret = PSQ_LOAD(arg, 0, 2);
#endif
    return ret;
}

static inline f32 OSu8tof32(u8 in) {
    u8 tmp = in;
    return __OSu8tof32(&tmp);
}

static inline void __OSf32tou8(register f32 arg, volatile register u8* out) {
#ifdef __MWERKS__
    asm { psq_st arg, 0(out), 1, 2 }
#else
    PSQ_STORE(out, 0, arg, 2);
#endif
}

static inline u8 OSf32tou8(f32 in) {
    u32 out;
    __OSf32tou8(in, (u8*)&out);
    return *(u8*)&out;
}

static inline void lerpColor(u8* out, peColorSpline* s, u8* keys, f32 t) {
    f32 r0 = OSu8tof32(keys[0]);
    f32 g0 = OSu8tof32(keys[1]);
    f32 b0 = OSu8tof32(keys[2]);
    f32 r1 = OSu8tof32(keys[4]);
    f32 g1 = OSu8tof32(keys[5]);
    f32 b1 = OSu8tof32(keys[6]);
    s->cur[0] = OSf32tou8(r0 + t * (r1 - r0));
    s->cur[1] = OSf32tou8(g0 + t * (g1 - g0));
    s->cur[2] = OSf32tou8(b0 + t * (b1 - b0));
    out[0] = s->cur[0];
    out[1] = s->cur[1];
    out[2] = s->cur[2];
}

static inline f32 hermite(f32 p0, f32 p1, f32 m0, f32 m1, f32 h00, f32 h01, f32 h10, f32 h11, f32 w) {
    return w * (h10 * m0 + h11 * m1) + (h01 * p1 + h00 * p0);
}

extern "C" {

void peColorSplineGetValue(u8* out, peColorSpline* s, f32 t) {
    u8 count = s->count;
    u8 idx;
    u8 (*keys)[4];
    if (count >= 2) {
        keys = s->keys;
        gc_bef32* times;
        if (t <= 0.0f) {
            out[0] = keys[0][0];
            out[1] = keys[0][1];
            out[2] = keys[0][2];
            return;
        }
        if (t >= 1.0f) {
            keys += count - 1;
            out[0] = keys[0][0];
            out[1] = keys[0][1];
            out[2] = keys[0][2];
            return;
        }
        f32 diff = s->lastT - t;
        if (diff < 0.0f) {
            diff = -diff;
        }
        if (diff <= 0.00001f) {
            out[0] = s->cur[0];
            out[1] = s->cur[1];
            out[2] = s->cur[2];
            return;
        }
        s->lastT = t;
        if (count == 2)
            lerpColor(out, s, keys[0], t);
        else {
            gc_bef32* inv;
            idx = s->index;
            f32 u;
            times = (gc_bef32*)(keys + count);
            inv = times + count;
            if (t < times[idx]) {
                idx = 0;
                s->index = 0;
            }
            while (times[idx + 1] < t) {
                idx++;
                s->index = idx;
                if (idx >= count) {
                    return;
                }
            }
            u = (t - times[idx]) * inv[idx];
            keys += idx;
            lerpColor(out, s, keys[0], u);
        }
    }
}

f32 peSplineGetValue(peSpline* s, f32 t) {
    f32 w;
    u8 i;
    gc_bef32* r;
    gc_bef32* data;
    gc_bef32* q;
    gc_bef32* d;
    gc_bef32* p;
    u8 n;
    u8 type = s->flags & 3;
    if (type == 0) {
        return 1.0f;
    }
    n = s->count - 1;
    if (n < 1) {
        return 1.0f;
    }
    data = s->data;
    if (t <= 0.0f) {
        return data[0];
    }
    if (t >= 1.0f) {
        return data[n];
    }
    s->lastT = t;
    if (n == 1) {
        switch (type) {
        case 1:
        case 3:
            s->cur = data[4] * t + data[0];
            break;
        case 2:
            s->cur = data[1];
            break;
        }
        return s->cur;
    } else {
        i = 0;
        p = data + (n + 1);
        while ((w = *p) < t) {
            i++;
            t -= w;
            p++;
            if (i >= n) {
                return 1.0f;
            }
        }
        q = p + n;
        d = data + i;
        r = q + n;
        t = t * *q;
        switch (type) {
        case 3: {
            f32 square = t * t;
            f32 cube = square * t;
            f32 endTangent = cube - square;
            f32 endValue = (square + square - cube) - endTangent;
            f32 startValue = 1.0f - endValue;
            f32 startTangent = t + (endTangent - square);
            f32 minimum = (s->flags & 4) ? -1.0f : 0.0f;
            f32 value = startValue * d[0];
            value += endValue * d[1];
            value += w * (startTangent * r[0] + endTangent * r[n]);
            if (value < minimum) {
                value = minimum;
            } else if (value > 1.0f) {
                value = 1.0f;
            }
            s->cur = value;
            break;
        }
        case 1:
            s->cur = r[0] * t + d[0];
            break;
        case 2:
            s->cur = d[1];
            break;
        }
        return s->cur;
    }
}

}
