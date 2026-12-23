/* nitro/gx_load.h: copying palettes and tiles to VRAM.
 *
 * From our own matched code. Plain C types, because our files define u32 in two ways. `void *` is an
 * object whose type our files do not share yet. */
#ifndef NITRO_GX_LOAD_H_
#define NITRO_GX_LOAD_H_

#ifdef __cplusplus
extern "C" {
#endif

/* `offset` counts bytes from the start of the target area. */
void GX_LoadBGPltt(const void *src, unsigned int offset, unsigned int size);
void GXS_LoadBGPltt(const void *src, unsigned int offset, unsigned int size);
void GXS_LoadOBJ(const void *src, unsigned int offset, unsigned int size);
/* Begin and End stand around the copies to extended palettes and textures. */
void GX_BeginLoadOBJExtPltt(void);
void GX_LoadOBJExtPltt(const void *src, unsigned int offset, unsigned int size);
void GXS_LoadOBJExtPltt(const void *src, unsigned int offset, unsigned int size);
void GXS_LoadBGExtPltt(const void *src, unsigned int offset, unsigned int size);
void GX_LoadOBJPltt(const void *src, unsigned int offset, unsigned int size);
void GXS_LoadOBJPltt(const void *src, unsigned int offset, unsigned int size);
void GX_LoadOBJ(const void *src, unsigned int offset, unsigned int size);
void GX_LoadBG3Scr(const void *src, unsigned int offset, unsigned int size);
void GX_BeginLoadTex(void);
void GX_LoadTex(const void *src, unsigned int offset, unsigned int size);
void GX_EndLoadTex(void);
void GX_BeginLoadTexPltt(void);
void GX_LoadTexPltt(const void *src, unsigned int offset, unsigned int size);
void GX_EndLoadTexPltt(void);

#ifdef __cplusplus
}
#endif

#endif
