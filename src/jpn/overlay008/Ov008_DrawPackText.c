#include "../game/ov008_core.h"

/* Draws one more line of the text of the pack, until the page is full or the text ends. */
void Ov008_DrawPackText(void) {
    gOv008_InfoPointer->frame += 1;
    gOv008_InfoPointer->nameTimer += 1;
    if (gOv008_InfoPointer->nameTimer >= gOv008_InfoPointer->nameWidth + 96) {
        gOv008_InfoPointer->nameTimer = 0;
    }
    if (gOv008_InfoPointer->drawing != 0) {
        char *tiles = (char *)G2_GetBG2CharPtr();

        Text_DrawWithOutline(&gOv008_InfoPointer->text, gOv008_InfoPointer->text.rest,
            tiles + PACK_TEXT_TILE * TILE_SIZE, 6, gOv008_InfoPointer->text.y, 12);
        if (Text_IsFinished(&gOv008_InfoPointer->text) != 0) {
            gOv008_InfoPointer->drawing = 0;
        } else if ((u32)gOv008_InfoPointer->text.y > 140) {
            gOv008_InfoPointer->morePages = 1;
            gOv008_InfoPointer->drawing = 0;
        }
    }
    Ov008_DrawNextPageSign(gOv008_InfoPointer->morePages);
}
