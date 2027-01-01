#include "game/ov019_core.h"

/* Entry n has the tiles of slot n % DRAWN_ROWS. For entry n - 1 the callers give
 * n + DRAWN_ROWS - 1, which is the same slot and never negative. */
#define DRAW_ENTRY(n, slot) \
    Ov019_DrawListRow(list, list->entries[(n) % list->count].duelist, (slot) % DRAWN_ROWS)

/* Reads keys, buttons, scroll bar and rows; returns 1 when the scene has to end.
 *
 * After a move the rows that came nearer are drawn, one row before they are needed: there are tiles
 * for DRAWN_ROWS rows. The keys only scroll when the cursor is at the edge. */
int Ov019_ReadListInput(DuelistList *list) {
    ScrollBar *scrollBar = &gOv005_ScrollBar;
    int i, oldTop, n;
    u32 planes;

    planes = (REG_DISPCNT & PLANES_MASK) >> 8;
    REG_DISPCNT = (REG_DISPCNT & ~PLANES_MASK) | PLANES(planes | PLANE_BG1 | PLANE_BG2);
    if (gKeys.held) {
        /* L or R hides the texts in front of the portrait. */
        if (gKeys.held & (KEY_L | KEY_R)) {
            planes = (REG_DISPCNT & PLANES_MASK) >> 8;
            REG_DISPCNT =
                (REG_DISPCNT & ~PLANES_MASK) | PLANES(planes & ~(PLANE_BG1 | PLANE_BG2));
        }
        if (list->button > BUTTON_NONE) {
            if (gKeys.pressed & KEY_A) {
                return Ov019_DoListAction(list, 2 - list->button);
            } else if (gKeys.pressed & KEY_B) {
                list->button = BUTTON_NONE;
                PLAY_SOUND(SOUND_RETURN);
            } else if (gKeys.pressed & (KEY_LEFT | KEY_RIGHT)) {
                list->button = 2 - (list->button - 1);
                PLAY_SOUND(SOUND_CURSOR);
            } else if (gKeys.repeated & KEY_DOWN) {
                list->button = BUTTON_NONE;
                PLAY_SOUND(SOUND_RETURN);
            } else if (gKeys.repeated & KEY_UP) {
                list->button = BUTTON_NONE;
                PLAY_SOUND(SOUND_RETURN);
            }
        } else {
            if (gKeys.pressed & KEY_A) {
                list->button = BUTTON_GO;
                PLAY_SOUND(SOUND_DECIDE);
            } else if (gKeys.pressed & KEY_B) {
                return Ov019_DoListAction(list, LIST_BACK);
            } else if (gKeys.repeated & KEY_DOWN) {
                if (list->cursor < SHOWN_ROWS(list) - 1) {
                    list->cursor++;
                    list->cursorCopy = list->cursor;
                    PLAY_SOUND(SOUND_CURSOR);
                    Ov019_DoListAction(list, LIST_SHOW_INFO);
                } else if (list->top + ROWS < list->count) {
                    list->top++;
                    n = list->top + ROWS;
                    DRAW_ENTRY(n, n);
                    Ov019_SetScrollBar(list);
                    PLAY_SOUND(SOUND_CURSOR);
                    Ov019_DoListAction(list, LIST_SHOW_INFO);
                }
            } else if (gKeys.repeated & KEY_UP) {
                if (list->cursor > 0) {
                    list->cursor--;
                    list->cursorCopy = list->cursor;
                    PLAY_SOUND(SOUND_CURSOR);
                    Ov019_DoListAction(list, LIST_SHOW_INFO);
                } else if (list->top > 0) {
                    list->top--;
                    n = list->top;
                    if (n - 1 >= 0) {
                        DRAW_ENTRY(n - 1, n + (DRAWN_ROWS - 1));
                    }
                    Ov019_SetScrollBar(list);
                    PLAY_SOUND(SOUND_CURSOR);
                    Ov019_DoListAction(list, LIST_SHOW_INFO);
                }
            } else if (gKeys.repeated & KEY_RIGHT) {
                if (list->top + ROWS < list->count) {
                    list->top += ROWS;
                    if (list->top + ROWS >= list->count) {
                        list->top = list->count - ROWS;
                    }
                    for (i = 0; i < ROWS; i++) {
                        n = list->top + i + 1;
                        DRAW_ENTRY(n, n);
                    }
                    Ov019_SetScrollBar(list);
                    PLAY_SOUND(SOUND_CURSOR);
                    Ov019_DoListAction(list, LIST_SHOW_INFO);
                }
            } else if (gKeys.repeated & KEY_LEFT) {
                if (list->top > 0) {
                    list->top -= ROWS;
                    if (list->top < 0) {
                        list->top = 0;
                    }
                    for (i = 0; i < ROWS; i++) {
                        n = list->top;
                        if (n - 1 + i >= 0) {
                            DRAW_ENTRY(n - 1 + i, n + i + (DRAWN_ROWS - 1));
                        }
                    }
                    Ov019_SetScrollBar(list);
                    PLAY_SOUND(SOUND_CURSOR);
                    Ov019_DoListAction(list, LIST_SHOW_INFO);
                }
            }
        }
    } else {
        if (Ov019_IsReleaseInRect(&gOv019_BackButton)) {
            return Ov019_DoListAction(list, LIST_BACK);
        }
        if (Ov019_IsReleaseInRect(gOv019_GoButton)) {
            return Ov019_DoListAction(list, LIST_GO);
        }
        if (list->count > ROWS) {
            oldTop = list->top;
            Ov005_UpdateScrollBar(scrollBar);
            list->top = scrollBar->value;
            switch (scrollBar->action) {
            case SCROLL_NONE:
                if (list->scrolling) {
                    list->scrolling = SCROLL_NONE;
                    list->button = BUTTON_NONE;
                    PLAY_SOUND(SOUND_CURSOR);
                    Ov019_DoListAction(list, LIST_SHOW_INFO);
                    return 0;
                }
                break;
            case SCROLL_BACK_ONE:
                n = list->top;
                if (n - 1 >= 0) {
                    DRAW_ENTRY(n - 1, n + (DRAWN_ROWS - 1));
                }
                list->scrolling = SCROLL_BACK_ONE;
                return 0;
            case SCROLL_ON_ONE:
                n = list->top + ROWS;
                DRAW_ENTRY(n, n);
                list->scrolling = SCROLL_ON_ONE;
                return 0;
            case SCROLL_BACK_PAGE:
                for (i = 0; i < ROWS; i++) {
                    n = list->top;
                    if (n - 1 + i >= 0) {
                        DRAW_ENTRY(n - 1 + i, n + i + (DRAWN_ROWS - 1));
                    }
                }
                list->scrolling = SCROLL_BACK_PAGE;
                return 0;
            case SCROLL_ON_PAGE:
                for (i = 0; i < ROWS; i++) {
                    n = list->top + i + 1;
                    DRAW_ENTRY(n, n);
                }
                list->scrolling = SCROLL_ON_PAGE;
                return 0;
            case SCROLL_THUMB:
                if (oldTop != list->top) {
                    for (i = 0; i < DRAWN_ROWS; i++) {
                        n = list->top;
                        if (n - 1 + i >= 0) {
                            DRAW_ENTRY(n - 1 + i, n + i + (DRAWN_ROWS - 1));
                        }
                    }
                }
                list->scrolling = SCROLL_THUMB;
                return 0;
            }
        }
        n = Ov019_GetTouchedRow(list);
        if (n >= 0 && n != list->cursor) {
            list->cursor = n;
            list->button = BUTTON_NONE;
            PLAY_SOUND(SOUND_CURSOR);
            Ov019_DoListAction(list, LIST_SHOW_INFO);
        }
    }
    return 0;
}
