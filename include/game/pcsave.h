#ifndef GAME_PCSAVE_H
#define GAME_PCSAVE_H
#include <dolphin/types.h>
#ifndef __MWERKS__
#ifdef __cplusplus
extern "C" {
#endif
extern void (*PortXD_SaveBegin)(void);
extern void (*PortXD_SaveEnd)(void);
extern s32 (*PortXD_FieldMenuFree)(void);
#ifdef __cplusplus
}
#endif
#endif
#endif
