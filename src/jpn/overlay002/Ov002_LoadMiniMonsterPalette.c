#include "../game/ov002_animation.h"
#include "ov002_core.h"

extern char gOv002_MiniMonsterPalettePath[];
extern void *File_Load(const char *path, int alignment, int group);
struct GraphicsFile;                /* game/graphics_file.h */
extern int Texture_Load(struct GraphicsFile *file, int texture, int palette);
extern void Task_Invoke(void *block);

int Ov002_LoadMiniMonsterPalette(Ov002Animation *unusedEffects) {
    struct GraphicsFile *palette = File_Load(gOv002_MiniMonsterPalettePath, 4, 0);

    Texture_Load(palette, -1, 11264);
    Task_Invoke(palette);
    return 1;
}
