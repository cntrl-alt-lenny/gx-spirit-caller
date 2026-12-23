/* nitro/gx.h: display modes, VRAM banks and palettes.
 *
 * From our own matched code. Plain C types, because our files define u32 in two ways. `void *` is an
 * object whose type our files do not share yet. */
#ifndef NITRO_GX_H_
#define NITRO_GX_H_

#ifdef __cplusplus
extern "C" {
#endif

void GX_SetGraphicsMode(unsigned int displayMode, unsigned int bgMode, unsigned int bg0Is3d);
void GXS_SetGraphicsMode(unsigned int bgMode);
/* The main engine on. */
void GX_DispOn(void);
/* -16 (black) to 16 (white). */
void GXx_SetMasterBrightness_(unsigned short *reg, int brightness);
/* Each bit of `banks` is one VRAM bank, bit 0 is bank A. LCDC is for the processor, ExtPltt for the extended
 * palettes, Sub for the sub engine. */
void GX_SetBankForLCDC(int banks);
void GX_SetBankForBG(int banks);
void GX_SetBankForOBJ(int banks);
void GX_SetBankForBGExtPltt(int banks);
void GX_SetBankForOBJExtPltt(int banks);
void GX_SetBankForTex(int banks);
void GX_SetBankForTexPltt(int banks);
void GX_SetBankForSubBG(int banks);
void GX_SetBankForSubOBJ(int banks);
void GX_SetBankForSubBGExtPltt(int banks);
void GX_SetBankForSubOBJExtPltt(int banks);
void GX_VRAMCNT_SetLCDC_(int banks);
/* Returns not 0 when the interrupt was on. */
int GX_VBlankIntr(int enable);

#ifdef __cplusplus
}
#endif

#endif
