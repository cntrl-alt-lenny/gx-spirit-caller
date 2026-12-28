typedef unsigned char u8;
typedef unsigned int u32;

#include "game/tile_surface.h"

extern int GetCharIndex1D(int x, int y, int w, int h, int sx, int sy);
extern void LetterChar(struct GlyphTile *a);

/* Draws a glyph at (x, y) on a canvas of sprite tiles. Pixel value 1 takes `color`. */
void DrawGlyph1D(TileSurface *canvas, G2dFont *font, int x, int y, int color, Glyph *glyph) {
    GlyphTile tile;
    u32 layout;
    int lowY, heightInTiles, widthInTiles;
    int width;
    int columns, rows, endColumn, endRow;
    int drawY, drawX, lowX;
    int tileX;
    u32 canvasWidth, canvasHeight;
    u8 *pixels;
    int column, row;
    int height;
    int tileBytes;
    int sy, sx;

    tileBytes = (canvas->bpp << 6) / 8;
    width = (u8)glyph->widths[1];
    canvasWidth = canvas->width;
    canvasHeight = canvas->height;
    height = font->info->cells->cellHeight;
    if (width == 0) {
        return;
    }
    if (x + width < 0) {
        return;
    }
    if (y + height < 0) {
        return;
    }
    column = x <= 0 ? 0 : (u32)x >> 3;
    row = y <= 0 ? 0 : (u32)y >> 3;
    endColumn = (u32)(x + width + 7) >> 3;
    if (endColumn >= canvasWidth) {
        endColumn = canvasWidth;
    }
    endRow = (u32)(y + height + 7) >> 3;
    if (endRow >= canvasHeight) {
        endRow = canvasHeight;
    }
    columns = endColumn - column;
    rows = endRow - row;
    if (columns < 0) {
        return;
    }
    if (rows < 0) {
        return;
    }
    pixels = canvas->pixels;
    if (x >= 0) {
        x &= 7;
    }
    if (y >= 0) {
        y &= 7;
    }
    lowX = x - columns * 8;
    lowY = y - rows * 8;
    tile.src = glyph->bits;
    tile.width = width;
    tile.colorBase = color - 1;
    tile.height = height;
    tile.bits = font->info->cells->bpp;
    tile.bpp = canvas->bpp;
    tile.stride = tile.bits * font->info->cells->cellWidth;
    layout = canvas->layout;
    widthInTiles = canvas->width;
    heightInTiles = canvas->height;
    sx = ((u8 *)&layout)[0];
    sy = ((u8 *)&layout)[1];
    for (drawY = y; drawY > lowY; drawY -= 8, row++) {
        tile.y = drawY;
        tileX = column;
        for (drawX = x; drawX > lowX; tileX++, drawX -= 8) {
            int index = GetCharIndex1D(tileX, row, widthInTiles, heightInTiles, sx, sy);

            tile.x = drawX;
            tile.dst = pixels + index * tileBytes;
            LetterChar(&tile);
        }
    }
}
