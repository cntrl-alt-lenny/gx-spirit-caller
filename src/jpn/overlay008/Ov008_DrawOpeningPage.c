#include "../game/ov008_core.h"

/* Draws the page. At the bottom is the button to open all packs, a sign that moves while that goes
 * on, or in the end the button to leave. */
void Ov008_DrawOpeningPage(void) {
    Sprite sprite;
    int frame;

    Ov008_DrawOpeningCursor(gOv008_OpeningPage.row);
    Ov008_DrawBoughtPacks();
    if (gOv008_OpeningPage.count > OPENING_ROWS) {
        Ov008_DrawScrollBar(gOv008_OpeningPage.first, gOv008_OpeningPage.count - OPENING_ROWS, 1);
    } else {
        Ov008_DrawScrollBar(gOv008_OpeningPage.first, gOv008_OpeningPage.count - OPENING_ROWS, 0);
    }
    if (gOv008_OpeningPage.allOpen) {
        DRAW_CELL(227, 164, IS_BUTTON_DOWN(BUTTON_BACK) ? CELL_BACK + 1 : CELL_BACK);
    } else if (!gOv008_OpeningPage.openingAll) {
        DRAW_CELL(86, 164, IS_BUTTON_DOWN(BUTTON_OPEN_ALL) ? CELL_OPEN_ALL + 1 : CELL_OPEN_ALL);
    } else {
        frame = (data_02103fcc.frame >> 4) & 3;
        if (frame == 3) {
            frame = 2;
        }
        sprite.attr01 = ATTR01_32X32 | ATTR01_256_COLOURS | ATTR01_X(227) | ATTR01_Y(164);
        sprite.attr2 = (frame * 8 + TILE_OPENING) | ATTR2_PALETTE(3);
        COPY_SPRITE(&sprite);
    }
    if (Ov008_HasMoreCardText()) {
        DRAW_CELL(227, 0, IS_BUTTON_DOWN(BUTTON_NEXT_PAGE) ? CELL_NEXT_PAGE + 1 : CELL_NEXT_PAGE);
    }
    gOv008_Shop.buttonsDown &= ~BUTTON_NEXT_PAGE;
    Ov008_DrawFrame();
}
