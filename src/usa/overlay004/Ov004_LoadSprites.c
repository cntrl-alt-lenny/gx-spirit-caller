#include "../game/ov004_core.h"

extern SpriteFiles gOv004_SpriteFileEndings;    /* "ncer" and so on */
extern char gOv004_SpritePathFormat[];

/* Loads the four files with this path, one for each ending. */
void Ov004_LoadSprites(SpriteSheet *sheet, const char *path, int engine, int pictureOffset,
                       int paletteSlot) {
    char *paths[4];
    char *endings[4];
    char buffers[4][32];
    int i;
    char *buffer;
    int vram;

    Ov004_FreeSprites(sheet);
    *(SpriteFiles *)endings = gOv004_SpriteFileEndings;
    buffer = buffers[0];
    for (i = 0; i < 4; i++) {
        OS_SPrintf(buffer, gOv004_SpritePathFormat, path, endings[i]);
        paths[i] = buffer;
        buffer += 32;
    }
    vram = engine == ENGINE_MAIN ? VRAM_2D_MAIN : VRAM_2D_SUB;
    SpriteSet_Load(&sheet->animationBank, &sheet->cellBank, sheet->sprites, pictureOffset,
                  paletteSlot * EXTENDED_PALETTE_SIZE, vram, (SpriteFiles *)paths,
                  paletteSlot > 0 ? 1 : 0, EXTENDED_PALETTE_SIZE, sheet->files);
    sheet->paletteSlot = paletteSlot;
    sheet->pictureOffset = pictureOffset;
}
