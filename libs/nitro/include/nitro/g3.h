/* nitro/g3.h: the 3D engine.
 *
 * From our own matched code. Plain C types, because our files define u32 in two ways. `void *` is an
 * object whose type our files do not share yet. */
#ifndef NITRO_G3_H_
#define NITRO_G3_H_

#ifdef __cplusplus
extern "C" {
#endif

void G3_LoadMtx43(const void *matrix);
void G3X_InitMtxStack(void);
/* Copies 16 words. Returns 0, or -1 while the engine is busy. */
int G3X_GetClipMtx(void *matrix);
void G3X_SetClearColor(int color, int alpha, short depth, int polygonId, int fog);

#ifdef __cplusplus
}
#endif

#endif
