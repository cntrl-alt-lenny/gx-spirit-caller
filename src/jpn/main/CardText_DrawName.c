#include "../game/card_text.h"
#include <nitro/mi.h>

extern char *Card_GetRubyName(int id);
extern char *Card_GetName(int id);
extern void Text_DrawWithRuby(signed char *string, char *tiles, int x, int y, int size);

/* The name occupies a 64-tile strip. Centre short names in the visible part. */
void CardText_DrawName(void) {
    u16 tiles[3][32];
    char *base;
    int left;
    int y;
    int x;

    base = Layer_GetTiles(gCardText.background);
    MIi_CpuClearFast(0, Layer_GetMap(gCardText.background), sizeof(tiles));
    MIi_CpuClearFast(0, (base + 0x220), 0x1800);
    Text_InitArea(&gTextState, 64, 3);
    if (gSave.language == 0) {
        Text_DrawWithRuby((signed char *)Card_GetRubyName(gCardText.id),
            base + 0x220, 1, 1, 12);
    } else {
        Text_DrawWithOutline(&gTextState, Card_GetName(gCardText.id),
            base + 0x220, 1, 6, 12);
    }
    gCardText.nameWidth = (gTextState.x + 6) & ~7;
    left = 0;
    if (gCardText.nameWidth <= gCardText.availableWidth) {
        left = ((gCardText.availableWidth - gCardText.nameWidth) / 8) / 2;
    }
    for (y = 0; y < 3; y++) {
        for (x = 0; x < 32; x++) {
            u16 tile;

            if (x < left) {
                tile = 0;
            } else {
                tile = 17 + y * 64 + (x - left);
            }
            tiles[y][x] = tile;
        }
    }
    MIi_CpuCopyFast(tiles, Layer_GetMap(gCardText.background), sizeof(tiles));
    gCardText.scroll = 0;
}
