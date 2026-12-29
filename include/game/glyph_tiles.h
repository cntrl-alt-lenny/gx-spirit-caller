#ifndef GAME_GLYPH_TILES_H_
#define GAME_GLYPH_TILES_H_

#include "game/types.h"

/* Eight rows of eight pixels at four or eight bits per pixel. */
typedef struct GlyphTile4 { unsigned int rows[8]; } GlyphTile4;
typedef struct GlyphTile8 { unsigned int rows[16]; } GlyphTile8;

extern void Text_BlitGlyph4bpp(u32 src, int x, int y, int size, int tilesPerRow, GlyphTile4 *dst,
    u32 rowBytes);
extern void Text_BlitGlyph8bpp(u32 src, int x, int y, int size, u32 paletteIndex, int tilesPerRow,
    GlyphTile8 *dst, int rowBytes);
extern void Text_BlitOutlineMask(u32 src, int x, int y, int size, int tilesPerRow, GlyphTile4 *dst,
    int rowBytes);
extern void Text_BlitShadowMask(u32 src, int x, int y, int size, int tilesPerRow, GlyphTile4 *dst,
    int rowBytes);

#endif
