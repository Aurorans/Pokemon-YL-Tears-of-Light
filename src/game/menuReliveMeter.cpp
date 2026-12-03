#include <dolphin/types.h>
#include <game/gcptr.h>
#include <dolphin/gx/GXVert.h>
#include <dolphin/gx/GXStruct.h>
#pragma peephole off

struct GSgfxVF;
enum GSgfxLayerID {};
enum GSgfxLayerType {};
#include <game/gsgfxlayer.h>

struct GSgfxLayer : public GSgfxLayerData {
public:
    void setRenderStateAndSelect(GSgfxVF*);
    void beginSurface(u16);
    void endSurface();
};
struct DarkPokemon { public: s32 getInitDarkPointDirect() const; s32 getDarkPointDirect() const; };
struct Pokemon { public: DarkPokemon* getDarkPokemon(); bool isDarkPokemon() const; };
extern "C" {
GSgfxLayer* GSgfxLayerFindByID(GCsptr);
GSgfxVF* GSgfxVFGetPredef(s32);
f32 timeGetLastFrameSec();
f64 sin(f64);
}
static f32 max_alpha  =  255.0f;
static f32 meterCount;
static void _menuDrawReliveMeterSub(DarkPokemon*, s32, s32, s32, s32, u8, GSgfxLayer*);
static void _menuDrawReliveMeterSubDpValue(s32, s32, s32, s32, s32, s32, u8, GSgfxLayer*);

inline void setup(GSgfxLayer* layer, u32 primitive) {
    (*(u32*)&layer->unk1998)  =  primitive;
    (*(u8*)&layer->hw.lineWidth)  =  6;
    (*(u32*)&layer->hw.lineOffset)  =  0;
    (*(u32*)&layer->dirty[0].geom) |=  4; (*(u32*)&layer->dirty[0].groups) |=  1;
    (*(u32*)&layer->dirty[1].geom) |=  4; (*(u32*)&layer->dirty[1].groups) |=  1;
    layer->setRenderStateAndSelect(GSgfxVFGetPredef(3));
}
inline void vertex(s32 x, s32 y, const GXColor& c) {
    GXWGFifo.s16  =  x; GXWGFifo.s16  =  y;
    GXWGFifo.u8 = c.r; GXWGFifo.u8 = c.g; GXWGFifo.u8 = c.b; GXWGFifo.u8 = c.a;
}
inline void rect(GSgfxLayer* layer, s32 x0, s32 y0, s32 x1, s32 y1, GXColor c) {
    setup(layer, 0x80); layer->beginSurface(4);
    vertex(x0, y0, c); vertex(x1, y0, c); vertex(x1, y1, c); vertex(x0, y1, c);
    layer->endSurface();
}
inline void line(GSgfxLayer* layer, s32 x0, s32 y0, s32 x1, s32 y1, GXColor c) {
    setup(layer, 0xA8); layer->beginSurface(2);
    vertex(x0, y0, c); vertex(x1, y1, c); layer->endSurface();
}
inline void meterRect(s32 left, s32 top, s32 width, s32 height, GXColor c, GSgfxLayer* layer) {
    setup(layer, 0x80); layer->beginSurface(4);
    vertex(left, top, c); vertex(left + width, top, c); vertex(left + width, top + height, c); vertex(left, top + height, c);
    layer->endSurface();
}
inline void meterLine(s32 left, s32 top, s32 deltaX, s32 deltaY, GXColor c, GSgfxLayer* layer) {
    setup(layer, 0xA8); layer->beginSurface(2);
    vertex(left, top, c); vertex(left + deltaX, top + deltaY, c); layer->endSurface();
}
extern "C" {
void menuDrawReliveMeter3(Pokemon* p, s32 x, s32 y, s32 w, s32 h, u8 alpha, s32 layerId) {
    GSgfxLayer* layer = GSgfxLayerFindByID(layerId);
    if (layer) _menuDrawReliveMeterSub(p->getDarkPokemon(), x, y, w, h, alpha, layer);
}
void menuDrawReliveMeterByDarkPokemon(DarkPokemon* p, s32 x, s32 y, s32 w, s32 h, u8 alpha, s32 layerId) {
    GSgfxLayer* layer = GSgfxLayerFindByID(layerId);
    if (layer) _menuDrawReliveMeterSub(p, x, y, w, h, alpha, layer);
}
void menuDrawReliveMeter(Pokemon* p, s32 w, s32 h, s32 layerId) {
    if (p->isDarkPokemon()) {
        GSgfxLayer* layer = GSgfxLayerFindByID(layerId);
        if (layer) _menuDrawReliveMeterSub(p->getDarkPokemon(), 0, 0, w, h, 255, layer);
    }
}
void menuDrawReliveUpdate() {meterCount += timeGetLastFrameSec();}
}
static void _menuDrawReliveMeterSub(DarkPokemon* p, s32 x, s32 y, s32 w, s32 h, u8 alpha, GSgfxLayer* layer) {
    s32 initial = p->getInitDarkPointDirect();
    s32 current = p->getDarkPointDirect();
    _menuDrawReliveMeterSubDpValue(initial, current, x, y, w, h, alpha, layer);
}
static void _menuDrawReliveMeterSubDpValue(s32 initial, s32 current, s32 x, s32 y, s32 w, s32 h, u8 alpha, GSgfxLayer* layer) {
    if (initial == 0) {
        return;
    }
    s32 widthPercent = w * 100 / 210;
    s32 segmentWidth = widthPercent * 40 / 100;
    s32 segmentHeight = (h * 100 / 16) * 14 / 100;
    s32 gap = 2;
    if (widthPercent < 50) {
        gap /= 2;
    }
    s32 segmentIndex;
    GXColor color;
    color.r = color.g = color.b = 0;
    color.a = alpha;
    meterRect(x, y, segmentWidth * 5 + gap * 4 + 2, segmentHeight + 2, color, layer);
    color.r = color.g = color.b = 117;
    color.a = alpha;
    for (segmentIndex = 0; segmentIndex < 5; segmentIndex++) {
        s32 backgroundOffset = segmentIndex * (segmentWidth + gap) + 1;
        meterRect(backgroundOffset + x, y + 1, segmentWidth, segmentHeight, color, layer);
    }
    if (current != 0) {
        s32 percent = current * 100 / initial;
        s32 count = percent / 20 + 1;
        if (count > 5) {
            count = 5;
        }
        color.r = 134;
        color.g = 0;
        color.b = 225;
        color.a = alpha;
        for (segmentIndex = 0; segmentIndex < count; segmentIndex++) {
            s32 bottom = segmentHeight + y;
            s32 segmentOffset = segmentIndex * (segmentWidth + gap) + 1;
            color.r = 134;
            color.g = 0;
            color.b = 225;
            color.a = alpha;
            if (count == segmentIndex + 1) {
                percent -= segmentIndex * 20;
                meterRect(segmentOffset + x, y + 1, segmentWidth * percent / 20, segmentHeight, color, layer);
                color.r = 174;
                color.g = 54;
                color.b = 225;
                color.a = alpha;
                meterLine(segmentOffset + x, y + 2, segmentWidth * percent / 20, 0, color, layer);
                color.r = 108;
                color.g = 0;
                color.b = 181;
                color.a = alpha;
                meterLine(segmentOffset + x, bottom + 1, segmentWidth * percent / 20, 0, color, layer);
            } else {
                meterRect(segmentOffset + x, y + 1, segmentWidth, segmentHeight, color, layer);
                color.r = 174;
                color.g = 54;
                color.b = 225;
                color.a = alpha;
                meterLine(segmentOffset + x, y + 2, segmentWidth, 0, color, layer);
                color.r = 108;
                color.g = 0;
                color.b = 181;
                color.a = alpha;
                meterLine(segmentOffset + x, bottom + 1, segmentWidth, 0, color, layer);
            }
        }
    } else {
        color.r = color.g = color.b = 255;
        f32 pulse = 6.2831855f * meterCount;
        pulse = 1.0f + (f32)sin(pulse);
        pulse = 150.0f * pulse;
        if (pulse >= max_alpha) {
            pulse = max_alpha;
        }
        u16 pulseAlpha = pulse;
        pulseAlpha = pulseAlpha * alpha / 255;
        for (segmentIndex = 0; segmentIndex < 5; segmentIndex++) {
            s32 bottom = segmentHeight + y;
            s32 segmentOffset = segmentIndex * (segmentWidth + gap) + 1;
            color.a = pulseAlpha;
            meterRect(segmentOffset + x, y + 1, segmentWidth, segmentHeight, color, layer);
            color.a = pulseAlpha * 75 / 100;
            meterLine(segmentOffset + x, y + 1, segmentWidth, 0, color, layer);
            meterLine(x + (segmentOffset + 1), y + 1, 0, segmentHeight, color, layer);
            meterLine(x + (segmentOffset + segmentWidth), y + 1, 0, segmentHeight, color, layer);
            meterLine(segmentOffset + x, bottom + 1, segmentWidth, 0, color, layer);
        }
    }
}
