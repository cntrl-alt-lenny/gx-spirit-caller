#include "../game/ov008_core.h"

#define LAST_FIRST (gOv008_Shop.packCount - COLUMNS)

/* What the pen does while it is down. The arrows of the scroll bar and those at the sides repeat;
 * buying, leaving and opening a pack happen when the pen goes up, in Ov008_UpdatePackList. */
void Ov008_TouchPackList(void) {
    int x, y;
    int columns, half, right;

    Touch_GetPoint(&x, &y);
    if (Ov008_IsTouched(TOUCH_BUY)) {
        if (Touch_IsPressed()) {
            gOv008_Shop.buyTouched = 1;
        }
        gOv008_Shop.buttonsDown |= BUTTON_BUY;
    } else {
        gOv008_Shop.buyTouched = 0;
    }
    if (Ov008_IsTouched(TOUCH_BACK)) {
        if (Touch_IsPressed()) {
            gOv008_Shop.backTouched = 1;
        }
        gOv008_Shop.buttonsDown |= BUTTON_BACK;
    } else {
        gOv008_Shop.backTouched = 0;
    }

    if (gOv008_Shop.packCount > COLUMNS) {
        if (Ov008_IsTouched(TOUCH_LEFT)) {
            gOv008_Shop.buttonsDown |= BUTTON_LEFT;
            if (gOv008_Shop.repeatDelay == 0) {
                if (gOv008_PackList.first != 0) {
                    gOv008_PackList.first--;
                    Ov008_LoadScrolledPacks(1, 0);
                    gOv008_Shop.repeatDelay = REPEAT_FRAMES;
                }
            } else {
                gOv008_Shop.repeatDelay--;
            }
        }
        if (Ov008_IsTouched(2, 65, 10, 81)) {
            if (gOv008_Shop.repeatDelay == 0) {
                if (gOv008_PackList.first != 0) {
                    gOv008_PackList.first--;
                    Ov008_LoadScrolledPacks(1, 0);
                    gOv008_Shop.repeatDelay = REPEAT_FRAMES;
                }
            } else {
                gOv008_Shop.repeatDelay--;
            }
        }
        if (Ov008_IsTouched(TOUCH_RIGHT)) {
            gOv008_Shop.buttonsDown |= BUTTON_RIGHT;
            if (gOv008_Shop.repeatDelay == 0) {
                if (gOv008_PackList.first < LAST_FIRST) {
                    gOv008_PackList.first = gOv008_PackList.first + 1;
                    Ov008_LoadScrolledPacks(1, 1);
                    gOv008_Shop.repeatDelay = REPEAT_FRAMES;
                }
            } else {
                gOv008_Shop.repeatDelay--;
            }
        }
        if (Ov008_IsTouched(246, 65, 254, 81)) {
            if (gOv008_Shop.repeatDelay == 0) {
                if (gOv008_PackList.first < LAST_FIRST) {
                    gOv008_PackList.first = gOv008_PackList.first + 1;
                    Ov008_LoadScrolledPacks(1, 1);
                    gOv008_Shop.repeatDelay = REPEAT_FRAMES;
                }
            } else {
                gOv008_Shop.repeatDelay--;
            }
        }
        if (Ov008_IsTouched(TOUCH_SCROLL_BAR)) {
            gOv008_Shop.buttonsDown |= BUTTON_SCROLL_BAR;
            Ov008_ScrollPackList(x);
            gOv008_Shop.repeatDelay = 0;
        }
    }

    columns = gOv008_Shop.packCount;
    if ((u32)columns > COLUMNS) {
        columns = COLUMNS;
    }
    half = 240 / (columns * 2);
    right = half + 8;
    right += half * columns * 2;
    right -= 16;
    if (Ov008_IsTouched(half - 8, 36, right, 100)) {
        /* The pack under the cursor before this touch: a second touch opens its page. */
        if (Touch_IsPressed()) {
            gOv008_PackList.selected = gOv008_PackList.first + gOv008_PackList.column;
        }
        Ov008_ChooseTouchedColumn(x);
    } else {
        gOv008_PackList.selected = NO_PACK;
    }

    if (Ov008_IsTouched(TOUCH_ALL)) {
        gOv008_Shop.buttonsDown |= BUTTON_ALL;
        if (Touch_IsPressed()) {
            if (gOv008_Shop.packs[gOv008_PackList.first + gOv008_PackList.column].stock != 0) {
                Ov008_OrderAll();
                PLAY_SOUND(SOUND_DECIDE);
            } else {
                PLAY_SOUND(SOUND_UNABLE);
            }
        }
    }
    if (Ov008_IsTouched(TOUCH_NONE)) {
        gOv008_Shop.buttonsDown |= BUTTON_NONE;
        if (Touch_IsPressed()) {
            if (gOv008_Shop.packs[gOv008_PackList.first + gOv008_PackList.column].stock != 0) {
                Ov008_OrderNone();
                PLAY_SOUND(SOUND_UNABLE);
            }
        }
    }
    if (!Ov008_HasMorePackText()) {
        return;
    }
    if (!Ov008_IsTouched(TOUCH_NEXT_PAGE)) {
        return;
    }
    gOv008_Shop.buttonsDown |= BUTTON_NEXT_PAGE;
}
