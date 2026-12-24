#include "../game/ov008_core.h"

/* Starts the text of the pack again, or its next page. Ov008_DrawPackText draws it line by line. */
void Ov008_StartPackText(int nextPage) {
    char *rest;
    char *tiles;

    tiles = (char *)G2_GetBG2CharPtr() + PACK_TEXT_TILE * TILE_SIZE;
    MIi_CpuClearFast(0, tiles, PACK_TEXT_COLUMNS * PACK_TEXT_ROWS * TILE_SIZE);
    if (nextPage != 0 && *(rest = gOv008_InfoPointer->text.rest) != 0) {
        gOv008_InfoPointer->text.y = 4;
        func_02001cec(&gOv008_InfoPointer->text, PACK_TEXT_COLUMNS, PACK_TEXT_ROWS);
        func_0200506c(&gOv008_InfoPointer->text, rest, tiles, 6, 4, 12);
        gOv008_InfoPointer->drawing = 1;
    } else {
        func_02001cec(&gOv008_InfoPointer->text, PACK_TEXT_COLUMNS, PACK_TEXT_ROWS);
        gOv008_InfoPointer->text.y = 4;
        gOv008_InfoPointer->text.flags |= TEXT_ONE_LINE;
        gOv008_InfoPointer->text.rest = func_0202c418(gOv008_InfoPointer->pack);
        gOv008_InfoPointer->drawing = 1;
        gOv008_InfoPointer->morePages = nextPage;
    }
    func_02001e74(&gOv008_InfoPointer->text, G2_GetBG2ScrPtr() + MAP_AT(12, 3), PACK_TEXT_TILE, 1);
}
