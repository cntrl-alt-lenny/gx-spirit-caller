#ifndef GAME_FONT_DRAWING_H_
#define GAME_FONT_DRAWING_H_

#include "game/g2d_binary_file.h"
#include "game/tile_surface.h"
#include "game/types.h"

/* Read font data and draw text on a character canvas. */

extern void ClearArea1D(TileSurface *s, unsigned int color, int x, int y, int w, int h);
extern void ClearAreaLine(TileSurface *s, unsigned int color, int x, int y, int w, int h);
extern void ClearChar(unsigned char *base, int off, int idx, int w, int n, unsigned int val,
    int unit);
extern void ClearContinuous(TileSurface *img, u32 v);
extern void DrawGlyph1D(TileSurface *canvas, G2dFont *font, int x, int y, int color, Glyph *glyph);
extern void DrawGlyphLine(TileSurface *img, G2dFont *font, int x, int y, int n, Glyph *src);
extern int GetCharIndex1D(int x, int y, int width, int height, int xShift, int yShift);
extern void InitCharCanvas(TileSurface *dst, void *pixels, int width, int height, int bpp,
    CanvasDraw draw, CanvasFill clear, CanvasClearArea clearArea, int layout);
extern void LetterChar(GlyphTile *a);
extern int NNS_G2dCharCanvasDrawChar(TileSurface *charCanvas, G2dFont *font, int x, int y,
    int colour, u16 key);
extern void NNS_G2dCharCanvasInitForBG(TileSurface *a, void *b, int c, int d, int e);
extern void NNS_G2dCharCanvasInitForOBJ1D(void *canvas, int chars, int width, int height, int bpp);
extern u16 NNS_G2dFontFindGlyphIndex(G2dFont *o, u32 key);
extern signed char *NNS_G2dFontGetCharWidthsFromIndex(G2dFont *o, u32 key);
extern void NNS_G2dFontInitUTF16(G2dFont *font, void *data);
extern void NNS_G2dMapScrToCharText(u16 *base, int w, int h, int startX, int startY, int stride,
    int tile, int palette);
extern int NNSi_G2dFontGetStringWidth(G2dFont *c, int spacing, const char *str, const char **end);
extern int NNSi_G2dFontGetTextHeight(G2dFont *c, int spacing, const char *str);
extern void NNSi_G2dFontGetTextRect(G2dTextSize *out, G2dFont *font, int hSpace, int spacing,
    const char *str);
extern int NNSi_G2dGetUnpackedFont(struct G2dBinaryFile *f, G2dFontInfo **out);
extern unsigned short NNSi_G2dSplitCharUTF16(const char **pp);
extern void NNSi_G2dTextCanvasDrawString(G2dTextCanvas *canvas, int x, int y, int colour,
    const char *text, const char **end);
extern void NNSi_G2dTextCanvasDrawText(G2dTextCanvas *canvas, int x, int y, int colour, int flags,
    const void *text);
extern void NNSi_G2dTextCanvasDrawTextAlign(G2dTextCanvas *canvas, int left, int y, int width,
    int colour, int flags, const char *text);
extern void NNSi_G2dTextCanvasDrawTextRect(G2dTextCanvas *canvas, int x, int y, int width,
    int height, int colour, int flags, const void *text);

#endif /* GAME_FONT_DRAWING_H_ */
