#ifndef GAME_FONT_RANGES_H
#define GAME_FONT_RANGES_H

typedef struct G2dGlyphRange {
    unsigned short lo, hi;
    unsigned short kind, pad;
    struct G2dGlyphRange *next;
    unsigned short data[1];
} G2dGlyphRange;

typedef struct G2dWidthRange {
    unsigned short lo, hi;
    struct G2dWidthRange *next;
    signed char data[]; /* Two or three bytes per glyph, according to unitSize. */
} G2dWidthRange;

#endif
