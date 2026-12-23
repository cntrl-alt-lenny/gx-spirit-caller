#include "../game/ov017_core.h"

/* Adds the sprites of a list: scroll bar, selection, rows and buttons. A button under the stylus
 * becomes the chosen one. */
int Ov017_AddListSprites(ChoiceList *list) {
    Button *button;
    int frame, palette, y, i;
    ScrollBar *scrollBar = &gOv005_ScrollBar;
    ClosetMenu *menu = &gOv017_Menu;

    if (list->count > ROWS) {
        frame = 0;
        if (scrollBar->action == SCROLL_BACK_ONE) {
            frame = 1;
        }
        Ov017_AddSpriteAt(menu, PDA_ARROW_UP, frame, 232, 15, 1, 1);
        frame = 0;
        if (scrollBar->action == SCROLL_ON_ONE) {
            frame = 1;
        }
        Ov017_AddSpriteAt(menu, PDA_ARROW_DOWN, frame, 232, 108, 1, 1);
        frame = 0;
        if (scrollBar->action == SCROLL_THUMB) {
            frame = 1;
        }
        Ov017_AddSpriteAt(menu, PDA_SCROLL_THUMB, frame, 232,
            Ov005_GetScrollThumbPosition(scrollBar), 1, 1);
    }

    /* The selection glows, but not while a button is chosen. */
    frame = -1;
    if (list->onButtons) {
        frame = 1;
    }
    Ov017_AddSpriteAt(menu, PDA_SELECTION, frame, 133, list->cursor * ROW_HEIGHT + 12, 1, 1);

    i = 0;
    y = 17;
    while (i < SHOWN_ROWS(list)) {
        u16 tile;

        palette = 1;
        tile = ((list->top + 1 + i) % DRAWN_ROWS) * CHOICE_TILES + CHOICES_TILE;
        if (i == list->cursor) {
            palette = 2;
        }
        if (list->kind == CHOOSE_SPIRIT) {
            Ov017_AddTextSprites(24, y, tile, palette, 192);
            Ov017_AddTextSprites(184 + (data_02104e6c.language != LANGUAGE_JAPANESE) * 8, y,
                (u16)(((list->top + 1 + i) % DRAWN_ROWS) * LEVEL_TILES + LEVELS_TILE), palette, 64);
            if (data_02104e6c.spiritStates[list->choices[list->top + i] - 1].rest) {
                Ov017_AddSpriteAt(menu, PDA_ASLEEP, 0, 9, y, 1, 1);
            }
        } else {
            Ov017_AddTextSprites(4, y, tile, palette, 224);
        }
        y += ROW_HEIGHT;
        i++;
    }

    y = data_02104e6c.language == LANGUAGE_JAPANESE ? PDA_OK_JAPANESE : PDA_OK;
    button = &gOv017_ListOkButton;
    frame = 0;
    if (Ov017_IsTouchInRect(button)) {
        list->button = LIST_OK;
        frame = 1;
    }
    Ov017_AddButtonSprite(menu, y, frame, button, -1, -1);
    if (Ov017_IsTouchInRect(&gOv017_ListBackButton)) {
        list->button = LIST_BACK;
    }
    if (list->onButtons) {
        Ov017_AddButtonSprite(menu, PDA_BUTTON_FRAME, -1, &gOv017_ListOkButton + list->button, -1,
            -1);
    }
    return 1;
}
