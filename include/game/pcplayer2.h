#ifndef GAME_PCPLAYER2_H
#define GAME_PCPLAYER2_H
#include <dolphin/types.h>

#ifdef __MWERKS__
#define PC_HERO_PAD 1
#else
struct GSvec;
#ifdef __cplusplus
extern "C" {
#endif
extern s32 (*PortXD_HeroMemberPad)(s32 member);
extern s32 (*PortXD_PlayerTwoMember)(void);
extern s32 (*PortXD_FieldCameraTarget)(struct GSvec* out);
extern s32 (*PortXD_HeroStepLimit)(s32 member, struct GSvec* before, struct GSvec* after);
extern s32 PortXD_TriggeredBy;
extern f32 (*PortXD_FieldCameraPullBack)(f32 distance);
extern s32 pcHeroPad;
s32 pcPlayerTwoMember(void);
f32 PortXD_HeroMoveRunMember(s32 member);
s32 heroMoveCheckEventMember(s32 member, void* out);
s32 pcPlayerTwoIsPeople(void* peopleWork);
s32 pcPlayerTwoResID(u32* group, u32* id);
void pcHeroMoveSetEventListP2(u8 kind, void* src, s32 count);
#ifdef __cplusplus
}
#endif
#define PC_HERO_PAD pcHeroPad
#endif

#endif
