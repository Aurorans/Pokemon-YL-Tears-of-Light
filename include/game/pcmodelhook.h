#ifndef GAME_PCMODELHOOK_H
#define GAME_PCMODELHOOK_H
#ifndef __MWERKS__
struct _GSmodel;
#ifdef __cplusplus
extern "C" {
#endif
extern void (*PortXD_ModelAfterAnim)(struct _GSmodel* model);
#ifdef __cplusplus
}
#endif
#endif

#endif
