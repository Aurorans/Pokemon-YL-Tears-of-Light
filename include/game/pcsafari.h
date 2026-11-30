#ifndef GAME_PCSAFARI_H
#define GAME_PCSAFARI_H
#include <dolphin/types.h>

#ifndef __MWERKS__
#ifdef __cplusplus
extern "C" {
#endif
extern u32 (*PortXD_FightMenuLabel)(u32 itemId, u32 msgId);
extern s32 (*PortXD_FightMenuCommand)(void* trainer, void* outPokemon, u16 id, s32 top);
extern s32 (*PortXD_TrainerSelectAction)(void* trainer, u32 side);
extern s32 (*PortXD_UseItemFlow)(void* action, void* outPokemon, u16 itemId);
extern void (*PortXD_SafariCatchRate)(void* target, u16 ball, u8* catchRate, u8* rate);
extern s32 (*PortXD_SkipShowTrainer)(void* trainer);
extern s32 (*PortXD_StatusBoxVeto)(void* outPokemon);
extern s32 (*PortXD_FightMenuDraw)(void* window, void* sprite, u32 spriteId);
#ifdef __cplusplus
}
#endif
#endif

#endif
