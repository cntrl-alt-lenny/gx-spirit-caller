#include "../game/ov008_core.h"

extern Pack data_ov008_021b2670[];         /* gOv008_Shop.packs */

typedef struct {
    u16 colours[4];
} CursorColours;

/* What all pages share. "Back" is missing from STEP_PAY until the page is opened again (STEP_LIST_AGAIN).
 * "Buy", "All" and "None", the price of the chosen pack and that of everything ordered are missing from
 * STEP_PAY to the step before STEP_LEAVE. The player's points always show. The shopping cart moves once
 * after an order. */
void Ov008_DrawFrame(void) {
    CursorColours colours = *(const CursorColours *)gOv008_CursorColours;
    Pack *pack;

    Ov008_PulseColours(DB_OBJ_PALETTE(0) + 7, colours.colours, 4, 0x600100);
    if (gOv008_Shop.step < STEP_PAY || gOv008_Shop.step >= STEP_LIST_AGAIN) {
        DRAW_CELL(227, 164, IS_BUTTON_DOWN(BUTTON_BACK) ? CELL_BACK + 1 : CELL_BACK);
    }
    if (gOv008_Shop.step < STEP_PAY || gOv008_Shop.step >= STEP_LEAVE) {
        DRAW_CELL(2, 164, IS_BUTTON_DOWN(BUTTON_BUY) ? CELL_BUY + 1 : CELL_BUY);
        DRAW_CELL(46, 164, IS_BUTTON_DOWN(BUTTON_ALL) ? CELL_ALL + 1 : CELL_ALL);
        DRAW_CELL(74, 164, IS_BUTTON_DOWN(BUTTON_NONE) ? CELL_NONE + 1 : CELL_NONE);
        DRAW_CELL(13, 7, CELL_PACK);
        Ov008_AddSprites(108, 172, SPRITES_BUTTONS, ANIMATION_CART, 0, BUTTONS_PICTURE,
            BUTTONS_COLOURS, 0);
        if (gOv008_Shop.cartTimer > 0) {
            CellAnimation *cart = gOv008_Shop.spriteSets[SPRITES_BUTTONS].sprites[ANIMATION_CART];

            NNS_G2dTickCellAnimation(cart, ONE_FRAME);
            if (cart->control.active != 0) {
                gOv008_Shop.cartTimer++;
            } else {
                NNS_G2dResetAnimCtrlState(cart);
                NNS_G2dSetAnimCtrlCurrentFrame(cart, 0);
                G2d_ApplyCellFrame(cart, 0);
                cart->control.active = 1;
                gOv008_Shop.cartTimer = 0;
            }
        }
    }
    DRAW_CELL(129, 3, CELL_COINS);
    pack = &data_ov008_021b2670[gOv008_PackList.first + gOv008_PackList.column];
    Ov008_DrawPoints(228, 2, gSave.points, 0);
    if (gOv008_Shop.step < STEP_PAY || gOv008_Shop.step >= STEP_LEAVE) {
        Ov008_DrawPoints(82, 6, pack->price, 1);
        Ov008_DrawPoints(209, 170, gOv008_CopiesPage.total, 0);
    }

    if (gOv008_Shop.step < STEP_TURN_ON) {
        return;
    }
    if (gOv008_Shop.step > STEP_BACK_TO_LIST) {
        return;
    }
    if (Ov008_HasMorePackText() != 0) {
        DRAW_CELL(227, 0, IS_BUTTON_DOWN(BUTTON_NEXT_PAGE) ? CELL_NEXT_PAGE + 1 : CELL_NEXT_PAGE);
    }
    gOv008_Shop.buttonsDown &= ~BUTTON_NEXT_PAGE;
}
