/* nnsys/g2d_load.h: NitroSystem: loading pictures.
 *
 * From our own matched code. Plain C types, because our files define u32 in two ways. `void *` is an
 * object whose type our files do not share yet. */
#ifndef NNSYS_G2D_LOAD_H_
#define NNSYS_G2D_LOAD_H_

#ifdef __cplusplus
extern "C" {
#endif

/* vram: 0 textures, 1 main screen, 2 sub screen. The proxy remembers where the data went. */
void NNS_G2dLoadPalette(const void *palette, int offset, int vram, void *proxy);
void NNS_G2dLoadImage1DMapping(const void *image, int offset, int vram, void *proxy);
void NNS_G2dInitImagePaletteProxy(void *proxy);
void NNS_G2dInitImageProxy(void *proxy);
/* NULL when the file has no such block. */
void *NNS_G2dFindBinaryBlock(void *file, int signature);

#ifdef __cplusplus
}
#endif

#endif
