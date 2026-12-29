/* nitro/g2.h: addresses of the background data, and blending.
 *
 * From our own matched code. Plain C types, because our files define u32 in two ways. `void *` is an
 * object whose type our files do not share yet. */
#ifndef NITRO_G2_H_
#define NITRO_G2_H_

#ifdef __cplusplus
extern "C" {
#endif

/* G2_ is the main screen's engine, G2S_ the sub engine. Char: tile pictures, Scr: the map,
 * 16 bits an entry. */
void *G2_GetBG0CharPtr(void);
void *G2_GetBG1CharPtr(void);
void *G2_GetBG2CharPtr(void);
void *G2_GetBG3CharPtr(void);
unsigned short *G2_GetBG0ScrPtr(void);
unsigned short *G2_GetBG1ScrPtr(void);
unsigned short *G2_GetBG2ScrPtr(void);
unsigned short *G2_GetBG3ScrPtr(void);
/* The sub engine's Char of BG0 and of BG1: */
void *Vram_GetSubBg0TileBase(void);
void *Vram_GetSubBg1TileBase(void);
void *G2S_GetBG2CharPtr(void);
void *G2S_GetBG3CharPtr(void);
unsigned short *G2S_GetBG0ScrPtr(void);
unsigned short *G2S_GetBG1ScrPtr(void);
unsigned short *G2S_GetBG2ScrPtr(void);
unsigned short *G2S_GetBG3ScrPtr(void);
/* reg is the blend register of the engine. Mixes planes1 with planes2 behind them; weights go up to 16. */
void G2x_SetBlendAlpha_(volatile unsigned short *reg, int planes1, int planes2, int weight1, int weight2);

#ifdef __cplusplus
}
#endif

#endif
