/* The copies page: every copy of one pack, to be ordered one by one.
 *
 * One file because the state is defined here: the original loads its address twice in a function,
 * and mwccarm does that only in the file that defines the object. */
#include "game/ov008_core.h"

CopiesPage gOv008_CopiesPage = {0};

/* The arithmetic of the original for a step back: 0xffff, not -1. */
#define PREVIOUS(row) ((u16)((row) + 0xffff))
#define SCROLL_UP 0xfffc            /* -SCROLL_STEPS */

/* Opens the page for the selected pack; the total price stays. With `reset` everything is
 * cleared. */
void Ov008_InitCopiesPage(int reset) {
    u32 total = gOv008_CopiesPage.total;
    int row;
    u16 stock;

    MIi_CpuClearFast(0, &gOv008_CopiesPage, sizeof(CopiesPage));
    if (reset != 0) {
        return;
    }
    row = gOv008_PackList.selected;
    stock = gOv008_Shop.packs[row].stock;
    gOv008_CopiesPage.rows = stock / COPIES_IN_ROW;
    if (stock % COPIES_IN_ROW != 0) {
        gOv008_CopiesPage.rows++;
    }
    gOv008_CopiesPage.selected = stock;
    gOv008_CopiesPage.marks[0] = gOv008_Shop.packs[row].ordered[0];
    gOv008_CopiesPage.marks[1] = gOv008_Shop.packs[row].ordered[1];
    gOv008_CopiesPage.total = total;
}

/* Moves the page to where the pen is on the scroll bar. */
void Ov008_ScrollCopiesPage(int y) {
    int row = gOv008_CopiesPage.firstRow;

    Ov008_GetTouchedScroll(y, &row, gOv008_CopiesPage.rows - COPY_ROWS);
    if (row != gOv008_CopiesPage.firstRow) {
        if (gOv008_CopiesPage.firstRow < row) {
            gOv008_CopiesPage.scroll = SCROLL_STEPS;
        } else {
            gOv008_CopiesPage.scroll = -SCROLL_STEPS;
        }
        gOv008_CopiesPage.firstRow = row;
    }
}

/* What the pen does while it is down: buttons, scroll bar, and the copies, which are ordered or not
 * by touching them. The strips above and under the copies scroll too. */
void Ov008_TouchCopiesPage(void) {
    int x, y, i, top, half, count, old, copyX, copyY;
    u16 copy;

    func_02006110(&x, &y);
    if (Ov008_IsTouched(TOUCH_BUY)) {
        if (func_02006164()) {
            gOv008_Shop.buyTouched = 1;
        }
        gOv008_Shop.buttonsDown |= BUTTON_BUY;
    } else {
        gOv008_Shop.buyTouched = 0;
    }
    if (Ov008_IsTouched(TOUCH_BACK)) {
        if (func_02006164()) {
            gOv008_Shop.backTouched = 1;
        }
        gOv008_Shop.buttonsDown |= BUTTON_BACK;
    } else {
        gOv008_Shop.backTouched = 0;
    }

    if (gOv008_CopiesPage.rows > COPY_ROWS) {
        if (Ov008_IsTouched(TOUCH_UP)) {
            gOv008_Shop.buttonsDown |= BUTTON_UP;
            gOv008_CopiesPage.buttonsDown = gOv008_Shop.buttonsDown;
            if (gOv008_Shop.repeatDelay == 0) {
                if (gOv008_CopiesPage.firstRow != 0) {
                    gOv008_CopiesPage.firstRow = PREVIOUS(gOv008_CopiesPage.firstRow);
                    gOv008_CopiesPage.scroll = SCROLL_UP;
                    gOv008_Shop.repeatDelay = REPEAT_FRAMES;
                }
            } else {
                gOv008_Shop.repeatDelay--;
            }
        }
        if (Ov008_IsTouched(TOUCH_STRIP_ABOVE)) {
            if (gOv008_Shop.repeatDelay == 0) {
                if (gOv008_CopiesPage.firstRow != 0) {
                    gOv008_CopiesPage.firstRow = PREVIOUS(gOv008_CopiesPage.firstRow);
                    gOv008_CopiesPage.scroll = SCROLL_UP;
                    gOv008_Shop.repeatDelay = REPEAT_FRAMES;
                }
            } else {
                gOv008_Shop.repeatDelay--;
            }
        }
        if (Ov008_IsTouched(TOUCH_DOWN)) {
            gOv008_Shop.buttonsDown |= BUTTON_DOWN;
            gOv008_CopiesPage.buttonsDown = gOv008_Shop.buttonsDown;
            if (gOv008_Shop.repeatDelay == 0) {
                if (gOv008_CopiesPage.rows - COPY_ROWS > gOv008_CopiesPage.firstRow) {
                    gOv008_CopiesPage.firstRow = gOv008_CopiesPage.firstRow + 1;
                    gOv008_CopiesPage.scroll = SCROLL_STEPS;
                    gOv008_Shop.repeatDelay = REPEAT_FRAMES;
                }
            } else {
                gOv008_Shop.repeatDelay--;
            }
        }
        if (Ov008_IsTouched(TOUCH_STRIP_UNDER)) {
            if (gOv008_Shop.repeatDelay == 0) {
                if (gOv008_CopiesPage.rows - COPY_ROWS > gOv008_CopiesPage.firstRow) {
                    gOv008_CopiesPage.firstRow = gOv008_CopiesPage.firstRow + 1;
                    gOv008_CopiesPage.scroll = SCROLL_STEPS;
                    gOv008_Shop.repeatDelay = REPEAT_FRAMES;
                }
            } else {
                gOv008_Shop.repeatDelay--;
            }
        }
        if (Ov008_IsTouched(TOUCH_SCROLL_BAR_VERTICAL)) {
            Ov008_ScrollCopiesPage(y);
            gOv008_Shop.buttonsDown |= BUTTON_SCROLL_BAR;
            gOv008_CopiesPage.buttonsDown = gOv008_Shop.buttonsDown;
        }
    }

    /* The places as in Ov008_DrawCopies, but two rows start one pixel higher here (22, not 23). */
    count = gOv008_Shop.packs[gOv008_PackList.selected].stock;
    top = count > COPIES_IN_ROW ? 22 : 56;
    count -= gOv008_CopiesPage.firstRow * COPIES_IN_ROW;
    if (count > COPIES_IN_ROW * COPY_ROWS) {
        count = COPIES_IN_ROW * COPY_ROWS;
    }
    if (gOv008_Shop.packs[gOv008_PackList.selected].stock > COPIES_IN_ROW * COPY_ROWS) {
        half = 200 / ((count > COPIES_IN_ROW ? COPIES_IN_ROW : count) * 2);
    } else {
        half = 232 / ((count > COPIES_IN_ROW ? COPIES_IN_ROW : count) * 2);
    }
    for (i = 0; i < count; i++) {
        copyX = half * (i % COPIES_IN_ROW * 2 + 1) - 4;
        copyY = top + i / COPIES_IN_ROW * 70;
        if (Ov008_IsTouched(copyX, copyY, copyX + 32, copyY + 64)) {
            old = gOv008_CopiesPage.cursor;
            gOv008_CopiesPage.cursor = i;
            if (func_02006164()) {
                gOv008_CopiesPage.selected = gOv008_CopiesPage.firstRow * COPIES_IN_ROW
                    + gOv008_CopiesPage.cursor;
                copy = gOv008_CopiesPage.selected;
                if (gOv008_CopiesPage.marks[copy / 32] & (1 << (copy % 32))) {
                    gOv008_CopiesPage.marks[copy / 32] &= ~(1 << (copy % 32));
                    Ov008_UpdateTotalPrice();
                    PLAY_SOUND(SOUND_UNABLE);
                } else {
                    gOv008_CopiesPage.marks[copy / 32] |= 1 << (copy % 32);
                    Ov008_UpdateTotalPrice();
                    if (gOv008_Shop.cartTimer == 0) {
                        gOv008_Shop.cartTimer++;
                    }
                    PLAY_SOUND(SOUND_DECIDE);
                }
            } else if (old != gOv008_CopiesPage.cursor) {
                PLAY_SOUND(SOUND_CURSOR);
            }
            break;
        }
    }

    if (Ov008_IsTouched(TOUCH_ALL)) {
        gOv008_Shop.buttonsDown |= BUTTON_ALL;
        if (func_02006164()) {
            count = gOv008_Shop.packs[gOv008_PackList.selected].stock;
            for (i = 0; i < count; i++) {
                gOv008_CopiesPage.marks[i / 32] |= 1 << (i % 32);
            }
            Ov008_UpdateTotalPrice();
            if (gOv008_Shop.cartTimer == 0) {
                gOv008_Shop.cartTimer++;
            }
            PLAY_SOUND(SOUND_DECIDE);
        }
    }
    if (Ov008_IsTouched(TOUCH_NONE)) {
        gOv008_Shop.buttonsDown |= BUTTON_NONE;
        if (func_02006164()) {
            count = gOv008_Shop.packs[gOv008_PackList.selected].stock;
            for (i = 0; i < count; i++) {
                gOv008_CopiesPage.marks[i / 32] &= ~(1 << (i % 32));
            }
            Ov008_UpdateTotalPrice();
            PLAY_SOUND(SOUND_UNABLE);
        }
    }
    if (Ov008_HasMorePackText() && Ov008_IsTouched(TOUCH_NEXT_PAGE)) {
        gOv008_Shop.buttonsDown |= BUTTON_NEXT_PAGE;
    }
}

/* Draws the copies, the cursor, and a tick on those that are ordered. While the page scrolls there
 * is one row more, and no cursor. */
void Ov008_DrawCopies(int scroll) {
    int stock = gOv008_Shop.packs[gOv008_PackList.selected].stock;
    int i, count = stock, offset = 0, slot, x, y, copy, half, top, row;
    Sprite sprite;

    row = gOv008_CopiesPage.firstRow;
    top = stock > COPIES_IN_ROW ? 23 : 56;
    slot = gOv008_PackList.first % LIST_SLOTS + gOv008_PackList.column;
    if (scroll != 0) {
        if (scroll > 0) {
            offset = (SCROLL_STEPS - scroll) * 18;
            row--;
        } else {
            offset = scroll * -18;
        }
        copy = row * COPIES_IN_ROW;
        count -= copy;
        if (count > COPIES_IN_ROW * (COPY_ROWS + 1)) {
            count = COPIES_IN_ROW * (COPY_ROWS + 1);
        }
        if (gOv008_CopiesPage.cursor > count - (COPIES_IN_ROW + 1)) {
            gOv008_CopiesPage.cursor = count - (COPIES_IN_ROW + 1);
        }
    } else {
        copy = row * COPIES_IN_ROW;
        count -= copy;
        if (count > COPIES_IN_ROW * COPY_ROWS) {
            count = COPIES_IN_ROW * COPY_ROWS;
        }
        if (gOv008_CopiesPage.cursor > count - 1) {
            gOv008_CopiesPage.cursor = count - 1;
        }
    }

    if ((u32)stock > COPIES_IN_ROW * COPY_ROWS) {
        half = 200 / ((count > COPIES_IN_ROW ? COPIES_IN_ROW : count) * 2);
    } else {
        half = 232 / ((count > COPIES_IN_ROW ? COPIES_IN_ROW : count) * 2);
    }
    if (slot > LIST_SLOTS - 1) {
        slot -= LIST_SLOTS;
    }
    for (i = 0; i < count; i++) {
        sprite.attr2 = (slot * 16 + TILE_PACKS) | ATTR2_PRIORITY(3);
        x = half * ((i % COPIES_IN_ROW) * 2 + 1) - 4;
        y = (i / COPIES_IN_ROW) * 70 + top;
        sprite.attr01 = ATTR01_Y(y - offset) | (ATTR01_32X64 | ATTR01_256_COLOURS) | ATTR01_X(x);
        COPY_SPRITE(&sprite);
        if (i == gOv008_CopiesPage.cursor && scroll == 0) {
            Ov008_DrawPackCursor(x - 2, y - 2);
        }
        if (gOv008_CopiesPage.marks[copy / 32] & (1 << (copy % 32))) {
            Ov008_AddSprites(x + 4, y + 16 - offset, SPRITES_BUTTONS, ANIMATION_BUTTONS, CELL_TICK,
                BUTTONS_PICTURE, BUTTONS_COLOURS, 3);
        }
        copy++;
    }
}

/* Draws the page and lets it scroll on. */
void Ov008_DrawCopiesPage(void) {
    Ov008_DrawCopies((signed char)gOv008_CopiesPage.scroll);
    if (gOv008_CopiesPage.scroll != 0) {
        gOv008_Shop.buttonsDown = gOv008_CopiesPage.buttonsDown;
        if ((signed char)gOv008_CopiesPage.scroll > 0) {
            gOv008_CopiesPage.scroll--;
        } else if ((signed char)gOv008_CopiesPage.scroll < 0) {
            gOv008_CopiesPage.scroll++;
        }
    }
    if (gOv008_CopiesPage.rows > COPY_ROWS) {
        Ov008_DrawScrollBar(gOv008_CopiesPage.firstRow, gOv008_CopiesPage.rows - COPY_ROWS, 1);
    }
    Ov008_DrawFrame();
}

/* Reads the pen and the keys: A orders a copy or not, L orders all, R none, X buys and B goes back.
 * Returns COPIES_... */
int Ov008_UpdateCopiesPage(void) {
    if (gOv008_CopiesPage.scroll == 0) {
        if (func_0200617c()) {
            if (gOv008_Shop.backTouched) {
                gOv008_Shop.packs[gOv008_PackList.selected].ordered[0] = gOv008_CopiesPage.marks[0];
                gOv008_Shop.packs[gOv008_PackList.selected].ordered[1] = gOv008_CopiesPage.marks[1];
                PLAY_SOUND(SOUND_RETURN);
                return COPIES_BACK;
            } else if (gOv008_Shop.buyTouched) {
                if (gOv008_CopiesPage.total > data_02104f4c.points) {
                    PLAY_SOUND(SOUND_UNABLE);
                    return COPIES_TOO_EXPENSIVE;
                } else if ((int)gOv008_CopiesPage.total > 0
                        && gOv008_CopiesPage.total <= data_02104f4c.points) {
                    gOv008_Shop.packs[gOv008_PackList.selected].ordered[0]
                        = gOv008_CopiesPage.marks[0];
                    gOv008_Shop.packs[gOv008_PackList.selected].ordered[1]
                        = gOv008_CopiesPage.marks[1];
                    PLAY_SOUND(SOUND_DECIDE);
                    return COPIES_BUY;
                }
            }
        } else if (func_02006194()) {
            Ov008_TouchCopiesPage();
        } else {
            gOv008_CopiesPage.buttonsDown = 0;
            if (data_02104bac.pressed & KEY_A) {
                int copy = gOv008_CopiesPage.firstRow * COPIES_IN_ROW + gOv008_CopiesPage.cursor;

                if (gOv008_CopiesPage.marks[copy / 32] & (1 << (copy % 32))) {
                    gOv008_CopiesPage.marks[copy / 32] &= ~(1 << (copy % 32));
                    Ov008_UpdateTotalPrice();
                    PLAY_SOUND(SOUND_UNABLE);
                } else {
                    gOv008_CopiesPage.marks[copy / 32] |= 1 << (copy % 32);
                    Ov008_UpdateTotalPrice();
                    if (!gOv008_Shop.cartTimer) {
                        gOv008_Shop.cartTimer++;
                    }
                    PLAY_SOUND(SOUND_DECIDE);
                }
            } else if (data_02104bac.repeated & KEY_LEFT) {
                if (gOv008_CopiesPage.cursor < COPIES_IN_ROW) {
                    if (gOv008_CopiesPage.cursor == 0) {
                        gOv008_CopiesPage.cursor = COPIES_IN_ROW - 1;
                    } else {
                        gOv008_CopiesPage.cursor--;
                    }
                    PLAY_SOUND(SOUND_CURSOR);
                } else {
                    if (gOv008_CopiesPage.cursor == COPIES_IN_ROW) {
                        gOv008_CopiesPage.cursor = COPIES_IN_ROW * COPY_ROWS - 1;
                    } else {
                        gOv008_CopiesPage.cursor--;
                    }
                    PLAY_SOUND(SOUND_CURSOR);
                }
            } else if (data_02104bac.repeated & KEY_RIGHT) {
                if (gOv008_CopiesPage.cursor < COPIES_IN_ROW) {
                    gOv008_CopiesPage.cursor = (gOv008_CopiesPage.cursor + 1) % COPIES_IN_ROW;
                    PLAY_SOUND(SOUND_CURSOR);
                } else {
                    gOv008_CopiesPage.cursor = (gOv008_CopiesPage.cursor + 1) % COPIES_IN_ROW
                        + COPIES_IN_ROW;
                    PLAY_SOUND(SOUND_CURSOR);
                }
            } else if (data_02104bac.repeated & KEY_UP) {
                if (gOv008_CopiesPage.cursor >= COPIES_IN_ROW) {
                    gOv008_CopiesPage.cursor -= COPIES_IN_ROW;
                    PLAY_SOUND(SOUND_CURSOR);
                } else if (gOv008_CopiesPage.firstRow) {
                    gOv008_CopiesPage.firstRow--;
                    PLAY_SOUND(SOUND_CURSOR);
                    gOv008_CopiesPage.scroll = SCROLL_UP;
                }
            } else if (data_02104bac.repeated & KEY_DOWN) {
                if (gOv008_CopiesPage.cursor < COPIES_IN_ROW) {
                    gOv008_CopiesPage.cursor += COPIES_IN_ROW;
                    PLAY_SOUND(SOUND_CURSOR);
                } else if (gOv008_CopiesPage.rows - COPY_ROWS > gOv008_CopiesPage.firstRow) {
                    gOv008_CopiesPage.firstRow++;
                    gOv008_CopiesPage.scroll = SCROLL_STEPS;
                    PLAY_SOUND(SOUND_CURSOR);
                }
            } else if (data_02104bac.pressed & KEY_B) {
                gOv008_Shop.packs[gOv008_PackList.selected].ordered[0] = gOv008_CopiesPage.marks[0];
                gOv008_Shop.packs[gOv008_PackList.selected].ordered[1] = gOv008_CopiesPage.marks[1];
                PLAY_SOUND(SOUND_RETURN);
                return COPIES_BACK;
            } else if (data_02104bac.pressed & KEY_L) {
                int i;
                int stock = gOv008_Shop.packs[gOv008_PackList.selected].stock;

                for (i = 0; i < stock; i++) {
                    gOv008_CopiesPage.marks[i / 32] |= 1 << (i % 32);
                }
                Ov008_UpdateTotalPrice();
                if (!gOv008_Shop.cartTimer) {
                    gOv008_Shop.cartTimer++;
                }
                PLAY_SOUND(SOUND_DECIDE);
            } else if (data_02104bac.pressed & KEY_R) {
                int i;
                int stock = gOv008_Shop.packs[gOv008_PackList.selected].stock;

                for (i = 0; i < stock; i++) {
                    gOv008_CopiesPage.marks[i / 32] &= ~(1 << (i % 32));
                }
                Ov008_UpdateTotalPrice();
                PLAY_SOUND(SOUND_UNABLE);
            } else if (data_02104bac.pressed & KEY_X) {
                if (gOv008_CopiesPage.total > data_02104f4c.points) {
                    PLAY_SOUND(SOUND_UNABLE);
                    return COPIES_TOO_EXPENSIVE;
                } else if ((int)gOv008_CopiesPage.total > 0
                        && gOv008_CopiesPage.total <= data_02104f4c.points) {
                    gOv008_Shop.packs[gOv008_PackList.selected].ordered[0]
                        = gOv008_CopiesPage.marks[0];
                    gOv008_Shop.packs[gOv008_PackList.selected].ordered[1]
                        = gOv008_CopiesPage.marks[1];
                    PLAY_SOUND(SOUND_DECIDE);
                    return COPIES_BUY;
                }
            }
        }
    }
    Ov008_UpdateInfoForPack();
    return COPIES_NOTHING;
}
