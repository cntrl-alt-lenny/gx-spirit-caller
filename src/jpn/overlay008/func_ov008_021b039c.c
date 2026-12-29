#include "../game/ov008_core.h"

/* What the pen does while it is down, but for the packs and cards, which Ov008_DrawBoughtPacks and
 * Ov008_DrawCards look after. The strips above and under the packs scroll too. The player can leave
 * only when all packs are open. */
void Ov008_TouchOpeningPage(void) {
    int x, y;

    Touch_GetPoint(&x, &y);
    if (gOv008_OpeningPage.count > OPENING_ROWS) {
        if (Ov008_IsTouched(TOUCH_UP)) {
            gOv008_Shop.buttonsDown |= BUTTON_UP;
            if (gOv008_Shop.repeatDelay == 0) {
                if (gOv008_OpeningPage.first != 0) {
                    gOv008_OpeningPage.first--;
                    Ov008_LoadScrolledPacksAndCards(1, 0);
                    if (!IS_OPENED(CHOSEN_COPY)) {
                        gOv008_OpeningPage.card = 0;
                    }
                    gOv008_Shop.repeatDelay = REPEAT_FRAMES;
                }
            } else {
                gOv008_Shop.repeatDelay--;
            }
        }
        if (Ov008_IsTouched(TOUCH_STRIP_ABOVE)) {
            if (gOv008_Shop.repeatDelay == 0) {
                if (gOv008_OpeningPage.first != 0) {
                    gOv008_OpeningPage.first--;
                    Ov008_LoadScrolledPacksAndCards(1, 0);
                    if (!IS_OPENED(CHOSEN_COPY)) {
                        gOv008_OpeningPage.card = 0;
                    }
                    gOv008_Shop.repeatDelay = REPEAT_FRAMES;
                }
            } else {
                gOv008_Shop.repeatDelay--;
            }
        }
        if (Ov008_IsTouched(TOUCH_DOWN)) {
            gOv008_Shop.buttonsDown |= BUTTON_DOWN;
            if (gOv008_Shop.repeatDelay == 0) {
                if (gOv008_OpeningPage.first < gOv008_OpeningPage.count - OPENING_ROWS) {
                    gOv008_OpeningPage.first++;
                    Ov008_LoadScrolledPacksAndCards(1, 1);
                    if (!IS_OPENED(CHOSEN_COPY)) {
                        gOv008_OpeningPage.card = 0;
                    }
                    gOv008_Shop.repeatDelay = REPEAT_FRAMES;
                }
            } else {
                gOv008_Shop.repeatDelay--;
            }
        }
        if (Ov008_IsTouched(TOUCH_STRIP_UNDER)) {
            if (gOv008_Shop.repeatDelay == 0) {
                if (gOv008_OpeningPage.first < gOv008_OpeningPage.count - OPENING_ROWS) {
                    gOv008_OpeningPage.first++;
                    Ov008_LoadScrolledPacksAndCards(1, 1);
                    if (!IS_OPENED(CHOSEN_COPY)) {
                        gOv008_OpeningPage.card = 0;
                    }
                    gOv008_Shop.repeatDelay = REPEAT_FRAMES;
                }
            } else {
                gOv008_Shop.repeatDelay--;
            }
        }
        if (Ov008_IsTouched(TOUCH_SCROLL_BAR_VERTICAL)) {
            Ov008_ScrollOpeningPage(y);
            gOv008_Shop.buttonsDown |= BUTTON_SCROLL_BAR;
        }
    }

    if (gOv008_OpeningPage.allOpen) {
        if (Ov008_IsTouched(TOUCH_BACK)) {
            if (Touch_IsPressed()) {
                gOv008_Shop.backTouched = 1;
            }
            gOv008_Shop.buttonsDown |= BUTTON_BACK;
        } else {
            gOv008_Shop.backTouched = 0;
        }
    } else if (gOv008_OpeningPage.openingAll == 0) {
        if (Ov008_IsTouched(TOUCH_OPEN_ALL)) {
            if (Touch_IsPressed()) {
                gOv008_OpeningPage.openAllTouched = 1;
            }
            gOv008_Shop.buttonsDown |= BUTTON_OPEN_ALL;
        } else {
            gOv008_OpeningPage.openAllTouched = 0;
        }
    }
    if (Ov008_HasMoreCardText()) {
        if (Ov008_IsTouched(TOUCH_NEXT_PAGE)) {
            if (Touch_IsPressed()) {
                gOv008_OpeningPage.nextPage = 1;
            }
            gOv008_Shop.buttonsDown |= BUTTON_NEXT_PAGE;
        }
    }
}
