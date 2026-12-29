#ifndef GAME_GLYPH_TILES_H_
#define GAME_GLYPH_TILES_H_

/* Eight rows of eight pixels at four or eight bits per pixel. */
typedef struct GlyphTile4 { unsigned int rows[8]; } GlyphTile4;
typedef struct GlyphTile8 { unsigned int rows[16]; } GlyphTile8;

#endif
