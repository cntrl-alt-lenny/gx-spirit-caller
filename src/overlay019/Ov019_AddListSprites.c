#include "game/ov019_core.h"

/* Adds the sprites of the lower screen: the dialog, the buttons, the selection, the scroll bar and
 * the rows. */
int Ov019_AddListSprites(DuelistList *list) {
    int frame;
    Button *button;
    ScrollBar *scrollBar;

    if (gOv019_Dialog.visible) {
        Ov019_AddDialogSprites(&gOv019_Dialog);
    }

    button = &gOv019_BackButton;
    frame = 0;
    if (Ov019_IsTouchInRect(button)) {
        frame = 1;
    }
    Ov019_AddButtonSprite(list, PDA_BACK, frame, button, -1, -1);

    if (list->count > 0) {
        int index = list->top + list->cursor;

        button = gOv019_GoButton;
        frame = 0;                  /* crossed out */
        if (list->entries[index].showPlace && list->entries[index].place) {
            if (SysWork_GetTime() != TIME_END_OF_DAY || GetSystemWork()->staysUp) {
                frame = 1;
                if (Ov019_IsTouchInRect(button)) {
                    frame = 2;
                }
            }
        }
        Ov019_AddButtonSprite(list, PDA_GO, frame, button, -1, -1);
        /* The selection glows, but not while a button is chosen. */
        Ov019_AddSpriteAt(list, PDA_SELECTION, list->button > 0 ? 1 : -1, 132,
            list->cursor * ROW_HEIGHT + 8, 2, 1);
    }
    if (list->button > 0) {
        Ov019_AddButtonSprite(list, list->button == BUTTON_BACK ? PDA_BUTTON_FRAME : PDA_GO_FRAME,
            -1, &gOv019_BackButton + (2 - list->button), -1, -1);
    }

    scrollBar = &gOv005_ScrollBar;
    if (list->count > ROWS) {
        frame = 0;
        if (scrollBar->action == SCROLL_BACK_ONE) {
            frame = 1;
        }
        Ov019_AddSpriteAt(list, PDA_ARROW_UP, frame, 232, 8, 2, 1);
        frame = 0;
        if (scrollBar->action == SCROLL_ON_ONE) {
            frame = 1;
        }
        Ov019_AddSpriteAt(list, PDA_ARROW_DOWN, frame, 232, 131, 2, 1);
        frame = 0;
        if (scrollBar->action == SCROLL_THUMB) {
            frame = 1;
        }
        Ov019_AddSpriteAt(list, PDA_SCROLL_THUMB, frame, 232,
            Ov005_GetScrollThumbPosition(scrollBar), 2, 1);
    }

    {
        int palette;
        int y, numberY, i;

        i = 0;
        y = 13;
        numberY = 12;
        for (; i < SHOWN_ROWS(list); i++) {
            int index;

            palette = 0;
            if (i == list->cursor) {
                palette = 2;
            }
            index = list->top + i;
            if (list->entries[index].showPlace) {
                int icon = PDA_PLACE_UNKNOWN;

                if (list->entries[index].place) {
                    icon = PDA_PLACE_OUTSIDE;
                    if (list->entries[index].place >= FIRST_PLACE_INSIDE) {
                        icon = PDA_PLACE_INSIDE;
                    }
                }
                Ov019_AddSpriteAt(list, icon, 0, 7, y, 2, 0);
            }
            Ov019_AddTextSprites(21, y,
                (u16)(NAMES_TILE + (list->top + i) % DRAWN_ROWS * NAME_TILES), (u16)palette, 160);
            Ov019_AddSpriteAt(list, PDA_DRAWS, 0, 211, y, 2, 0);
            Ov019_AddNumberSprite(211, numberY, 2, (list->top + i) % DRAWN_ROWS * 3 + 2, palette);
            Ov019_AddSpriteAt(list, PDA_LOSSES, 0, 185, y, 2, 0);
            Ov019_AddNumberSprite(185, numberY, 2, (list->top + i) % DRAWN_ROWS * 3 + 1, palette);
            Ov019_AddSpriteAt(list, PDA_WINS, 0, 159, y, 2, 0);
            Ov019_AddNumberSprite(159, numberY, 2, (list->top + i) % DRAWN_ROWS * 3, palette);
            y += ROW_HEIGHT;
            numberY += ROW_HEIGHT;
        }
    }
    return 1;
}
