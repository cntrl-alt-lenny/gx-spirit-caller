#include "../game/ov002_animation.h"
#include "ov002_core.h"
#include "../game/scene2d.h"

extern char gOv002_MiniMonsterPalettePath[];
struct GraphicsFile;                /* game/graphics_file.h */
extern int Texture_Load(struct GraphicsFile *file, int texture, int palette);

int Ov002_LoadMiniMonsterPalette(Ov002Animation *unusedEffects) {
    struct GraphicsFile *palette = File_Load(gOv002_MiniMonsterPalettePath, 4, 0);

    Texture_Load(palette, -1, 11264);
    Memory_Free(palette);
    return 1;
}
