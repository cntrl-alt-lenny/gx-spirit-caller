#ifndef GAME_DISPLAY_LOAD_H_
#define GAME_DISPLAY_LOAD_H_

#include "game/types.h"
#include <nitro/vec.h>

/* Initialise the display engines, upload graphics and set drawing parameters. */

extern void G3X_ClearFifo(void);
extern int G3X_GetMtxStackLevelPJ(int *level);
extern int G3X_GetMtxStackLevelPV(int *level);
extern void G3X_Init(void);
extern void G3X_InitTable(void);
extern void G3X_SetFog(int a, int b, int c, short d);
extern void G3X_SetOneDotDepth(int arg);
extern void G3_MultMtx33(const void *matrix);
extern void G3_MultMtx43(const void *matrix);
extern void G3i_LookAt_(Vec3 *eye, Vec3 *up, Vec3 *target, int load, int *out);
extern void G3i_OrthoW_(int top, int bottom, int nearz, int farz, int left, int right, int scale,
    int load, int *out);
extern void G3i_PerspectiveW_(int a, int b, int aspect, int nearz, int farz, int scale, int load,
    int *out);
extern void GXS_LoadBG0Scr(const void *src, unsigned int offset, u32 size);
extern void GXS_LoadBG1Scr(const void *src, unsigned int offset, u32 size);
extern void GXS_LoadOAM(const void *src, unsigned int offset, unsigned int size);
extern void GX_BeginLoadBGExtPltt(void);
extern void GX_DispOff(void);
extern void GX_EndLoadBGExtPltt(void);
extern void GX_Init(void);
extern void GX_InitGXState(void);
extern void GX_LoadBG1Char(const void *src, unsigned int offset, u32 size);
extern void GX_LoadBG1Scr(const void *src, unsigned int offset, u32 size);
extern void GX_LoadBG2Char(const void *src, unsigned int offset, u32 size);
extern void GX_LoadBG2Scr(const void *src, unsigned int offset, u32 size);
extern void GX_LoadBG3Char(const void *src, unsigned int offset, u32 size);
extern void GX_LoadBGExtPltt(void *src, int offset, int size);
extern void GX_LoadOAM(const void *src, unsigned int offset, unsigned int size);

#endif /* GAME_DISPLAY_LOAD_H_ */
