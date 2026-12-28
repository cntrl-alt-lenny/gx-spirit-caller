#ifndef GAME_TILE_SURFACE_H_
#define GAME_TILE_SURFACE_H_

#include "text_canvas.h"

/* One glyph into one tile, at (x, y) from its corner. */
typedef struct GlyphTile {
    unsigned char *dst;
    unsigned char *src;
    int x, y, width, height;
    int stride, bits, bpp;
    unsigned int colorBase;
} GlyphTile;

typedef struct Glyph {
    signed char *widths; /* left bearing, picture width and optional advance */
    unsigned char *bits;
} Glyph;

typedef struct TileSurface TileSurface;
typedef void (*CanvasDraw)(TileSurface *, G2dFont *, int, int, int, Glyph *);
typedef void (*CanvasFill)(TileSurface *, unsigned int);
typedef void (*CanvasClearArea)(TileSurface *, unsigned int, int, int, int, int);

struct TileSurface {
    unsigned char *pixels;
    int width, height;
    unsigned char bpp;
    unsigned char pad[3];
    union {
        unsigned int layout; /* sprite width and height shifts */
        int stride;          /* background tiles per row */
    };
    CanvasDraw draw;
    CanvasFill fill;
    CanvasClearArea clearArea;
};

#endif
