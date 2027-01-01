#ifndef GAME_TEXT_CANVAS_H_
#define GAME_TEXT_CANVAS_H_

typedef struct G2dFontCells {
    unsigned char cellWidth, cellHeight;
    unsigned short stride;
    unsigned char unk04[2];
    unsigned char bpp;
    unsigned char unk07;
    unsigned char data[1];
} G2dFontCells;

typedef struct G2dFontInfo {
    unsigned char unk00;
    signed char lineFeed;
    unsigned short fallback;
    /* 0x04: see Glyph.widths; for a glyph outside every width range. Its third byte is `old`, except
     * in old font files, where that holds `current`. */
    signed char widthsWithoutRange[2];
    signed char old;
    unsigned char current;
    struct G2dFontCells *cells;
    struct G2dWidthRange *widths;
    struct G2dGlyphRange *glyphs;
} G2dFontInfo;

typedef struct G2dFont {
    G2dFontInfo *info;
    unsigned short (*next)(const char **text);
    unsigned short oldFormat;
    unsigned short unitSize;
} G2dFont;

typedef struct G2dTextCanvas {
    struct TileSurface *charCanvas;
    G2dFont *font;
    int hSpace;
    int vSpace;
} G2dTextCanvas;

typedef struct G2dTextSize {
    int w, h;
} G2dTextSize;

#endif
