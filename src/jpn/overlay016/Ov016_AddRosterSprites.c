#include "../game/ov016_core.h"

/* The frame of a button: 1 while it is touched and no dialog is open. */
static inline int getButtonFrame(Button *button) {
    int frame = 0;

    if (Ov016_IsTouchInRect(button)) {
        frame = gOv016_Dialog.visible == 0 ? 1 : frame;
    }
    return frame;
}

/* Adds the sprites of both screens: the friend, the buttons, the scroll bar, the selection and the
 * rows. */
int Ov016_AddRosterSprites(Roster *roster) {
    ScrollBar *scrollBar = &gOv005_ScrollBar;
    Button *button;
    int frame;
    int y, numberY;
    int i;

    Ov016_AddFriendSprites(&gOv016_FriendInfo);
    button = &gOv016_RosterBackButton;
    Ov016_AddButtonSprite(&gOv016_Menu, PDA_BACK, getButtonFrame(button), button, -1, -1);
    button = gOv016_RosterButtons;
    Ov016_AddButtonSprite(&gOv016_Menu, data_02104e6c.language + PDA_ERASE, getButtonFrame(button),
        button, -1, -1);

    if (roster->count > ROWS) {
        frame = 0;
        if (scrollBar->action == SCROLL_BACK_ONE) {
            frame = 1;
        }
        Ov016_AddSpriteAt(&gOv016_Menu, PDA_ARROW_UP, frame, 232, 8, 2, 1);
        frame = 0;
        if (scrollBar->action == SCROLL_ON_ONE) {
            frame = 1;
        }
        Ov016_AddSpriteAt(&gOv016_Menu, PDA_ARROW_DOWN, frame, 232, 131, 2, 1);
        frame = 0;
        if (scrollBar->action == SCROLL_THUMB) {
            frame = 1;
        }
        Ov016_AddSpriteAt(&gOv016_Menu, PDA_SCROLL_THUMB, frame, 232,
            Ov005_GetScrollThumbPosition(scrollBar), 2, 1);
    }

    Ov016_AddSpriteAt(&gOv016_Menu, PDA_SELECTION, -1, 132, roster->cursor * ROW_HEIGHT + 8, 2, 1);
    for (i = 0, y = 13, numberY = 12; i < SHOWN_ROWS(roster); i++) {
        Ov016_AddTextSprites(21, y,
            (u16)((roster->top + i) % DRAWN_ROWS * NAME_TILES + NAMES_TILE), 5, 160);
        Ov016_AddSpriteAt(&gOv016_Menu, PDA_DRAWS, 0, 211, y, 2, 0);
        Ov016_AddNumberSprite(211, numberY, 2, (roster->top + i) % DRAWN_ROWS * 3 + 2);
        Ov016_AddSpriteAt(&gOv016_Menu, PDA_LOSSES, 0, 185, y, 2, 0);
        Ov016_AddNumberSprite(185, numberY, 2, (roster->top + i) % DRAWN_ROWS * 3 + 1);
        Ov016_AddSpriteAt(&gOv016_Menu, PDA_WINS, 0, 159, y, 2, 0);
        Ov016_AddNumberSprite(159, numberY, 2, (roster->top + i) % DRAWN_ROWS * 3);
        y += ROW_HEIGHT;
        numberY += ROW_HEIGHT;
    }
    return 1;
}
