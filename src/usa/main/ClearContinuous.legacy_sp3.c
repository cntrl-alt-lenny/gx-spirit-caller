#include "../game/font_drawing.h"
#include <nitro/mi.h>

typedef unsigned char u8;
typedef unsigned int u32;
#include "game/tile_surface.h"

void ClearContinuous(TileSurface *img, u32 v) {
    int depth = img->bpp;

    if (depth == 4) {
        v |= v << 4;
        v |= v << 8;
        v |= v << 16;
    } else {
        v |= v << 8;
        v |= v << 16;
    }
    u32 area = img->width * img->height;

    MIi_CpuClearFast(v, img->pixels, area * ((depth << 6) / 8));
}
