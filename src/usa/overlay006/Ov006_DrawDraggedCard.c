#include "../game/ov006_core.h"

extern void Vram_BeginSubBgPaletteLoad(void);                /* begins to load extended palettes */
extern void Vram_EndSubBgPaletteLoad(void);                /* ends it */

#define TILE_SIZE_256 (2 * TILE_SIZE)           /* with 256 colours */
enum { CARD_WIDTH = 24, CARD_HEIGHT = 32, FILE_SIZE = 32, FILE_LEFT = 2 };

/* The 32 x 32 sprite has six blank columns on each side and three blank rows above and below.
 * Copy 24 columns starting at column 2 and draw the picture one row lower. */
int Ov006_DrawDraggedCard(Drag *drag) {
    void *file;
    u16 *colours;
    int x;
    int y;
    int fileX;
    int picture;

    file = Card_LoadSmallPicture(0);
    colours = GraphicsFile_GetPalette(file);
    DC_FlushRange(colours, EXTENDED_PALETTE_SIZE);
    Vram_BeginSubBgPaletteLoad();
    GXS_LoadBGExtPltt(colours, 0x4400, EXTENDED_PALETTE_SIZE);      /* slot 2, palette 2 */
    Vram_EndSubBgPaletteLoad();
    Task_InvokeLocked(file);
    file = Card_LoadSmallPicture(drag->card);
    picture = (int)GraphicsFile_GetSpriteTiles(file);
    for (y = 0; y < CARD_HEIGHT; y++) {
        int fileY = y - 1;

        if (fileY >= 0 && fileY < FILE_SIZE) {
            for (x = 0; x < CARD_WIDTH; x++) {
                fileX = x + FILE_LEFT;
                if (fileX >= 0 && fileX < FILE_SIZE) {
                    /* As pointers these two are added up in another order. */
                    int to = x % 8 + ((int)G2S_GetBG2CharPtr()
                        + (x / 8 + y / 8 * MAP_COLUMNS + 1) * TILE_SIZE_256 + y % 8 * 8);
                    int column = fileX % 8;
                    int from = picture + (fileX / 8 + fileY / 8 * 4) * TILE_SIZE_256
                        + fileY % 8 * 8;

                    func_02094688((char *)(column + from), (char *)to, 1);
                }
            }
        }
    }
    Task_InvokeLocked(file);
    {
        int column;
        int row;

        for (row = 0; row < CARD_HEIGHT / 8; row++) {
            for (column = 0; column < CARD_WIDTH / 8; column++) {
                ((u16 (*)[MAP_COLUMNS])G2S_GetBG2ScrPtr())[row][column] =
                    (column + row * MAP_COLUMNS + 1) | MAP_PALETTE(2);
            }
        }
    }
    return 1;
}
