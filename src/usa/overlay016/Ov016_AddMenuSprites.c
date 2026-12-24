/* The friend menu itself: the first page on the lower screen, and what leads to the two others. */
#include "../game/ov016_core.h"

/* Back, then the two choices. */
Button gOv016_MenuButtons[3] = {
    { 228, 165, 26, 26, 2, 0 },
    { 18, 59, 220, 21, 2, 2 },
    { 18, 107, 220, 21, 2, 2 },
};

#define FADE_FRAMES 16
#define FADE_STEP(step) \
    GXx_SetMasterBrightness_(REG_MASTER_BRIGHT, (step)); \
    GXx_SetMasterBrightness_(REG_DB_MASTER_BRIGHT, (step))
/* While the friends are being saved, in frames. */
enum { SAVE_START = 8, SAVE_FADE = 48, SAVE_END = 64 };

/* Adds the sprites of the lower screen: the dialog and the page. */
int Ov016_AddMenuSprites(FriendMenu *menu) {
    int blocked = 0;
    int palette;
    Button cursor;

    if (gOv016_Dialog.visible != 0) {
        Ov016_AddDialogSprites(&gOv016_Dialog);
        blocked = 1;
    }
    switch (menu->page) {
    case PAGE_MENU:
        {
            Button *button = gOv016_MenuButtons;

            palette = MENU_FRAME_BACK;  /* here a frame */
            if (Ov016_IsTouchInRect(button) != 0) {
                if (blocked == 0) {
                    palette = MENU_FRAME_BACK_TOUCHED;
                }
            }
            Ov016_AddSprite(menu, 0, palette, button);
        }
        {
            Button *button = &gOv016_MenuButtons[MENU_CODE_INPUT];
            int frame;

            frame = MENU_FRAME_PLATE;
            palette = 1;
            if (Ov016_IsTouchInRect(button) != 0 && blocked == 0) {
                menu->choice = CHOICE_CODE_INPUT;
                frame = MENU_FRAME_PLATE_TOUCHED;
                Ov016_DrawMenuHelp(menu);
                palette = 2;
            }
            Ov016_AddSprite(menu, 0, frame, button);
            Ov016_AddTextSprites(0, gOv016_MenuButtons[MENU_CODE_INPUT].y + 3, CHECK_CODE_TILE,
                palette, 256);
        }
        {
            Button *button = &gOv016_MenuButtons[MENU_ROSTER];
            int frame;

            frame = MENU_FRAME_PLATE;
            palette = 1;
            if (Ov016_IsTouchInRect(button) != 0 && blocked == 0) {
                frame = MENU_FRAME_PLATE_TOUCHED;
                menu->choice = CHOICE_ROSTER;
                Ov016_DrawMenuHelp(menu);
                palette = 2;
            }
            Ov016_AddSprite(menu, 0, frame, button);
            Ov016_AddTextSprites(0, gOv016_MenuButtons[MENU_ROSTER].y + 3, CHECK_ROSTER_TILE,
                palette, 256);
        }
        if (func_02006190() == 0 && blocked == 0) {
            Button *button = &gOv016_MenuButtons[menu->choice + 1];

            cursor.x = button->x - 3;
            cursor.y = button->y - 3;
            cursor.order = button->order;
            cursor.priority = button->priority;
            Ov016_AddSprite(menu, 0, MENU_FRAME_CURSOR, &cursor);
        }
        Ov016_AddTextSprites(32, 10, TITLE_TILE, 3, 192);
        break;
    case PAGE_CODE_INPUT:
        Ov016_AddCodeSprites(&gOv016_CodeInput);
        break;
    case PAGE_ROSTER:
        Ov016_AddRosterSprites(&gOv016_Roster);
        break;
    }
    return 1;
}

/* Runs the dialog or the page, and fades both screens in and out. Returns 1 when the scene is
 * over. If the friends have changed, the dialog "Saving Friend Data." stays open meanwhile. */
int Ov016_UpdateMenu(FriendMenu *menu) {
    FriendMenuData *data = &gOv016_SceneState;
    int done = 0;

    if (gOv016_Dialog.visible != 0) {
        if (Ov016_UpdateDialog(&gOv016_Dialog)) {
            Ov016_CloseDialog(&gOv016_Dialog);
            /* 1 - choice: a comparison with CHOICE_YES does not match. */
            if ((menu->flags & MENU_ASKS_TO_ERASE) && 1 - gOv016_Dialog.choice) {
                Ov016_EraseFriend(&gOv016_Roster);
            }
            menu->flags = 0;
        }
        if (gOv016_Dialog.buttons == DIALOG_NO_BUTTON && data->friendsChanged != 0) {
            menu->timer += (menu->timer < SAVE_END);
            if (menu->timer == SAVE_START) {
                func_02009478(data->friends);
            }
            if (menu->timer >= SAVE_FADE) {
                if (menu->timer == SAVE_FADE) {
                    PLAY_SOUND(SOUND_RETURN);
                }
                FADE_STEP(SAVE_FADE - menu->timer);
            }
            if (menu->timer >= SAVE_END) {
                done = 1;
            }
        }
    } else {
        switch (menu->state) {
        case MENU_FADE_IN:
            menu->timer++;
            FADE_STEP(menu->timer - FADE_FRAMES);
            if (menu->timer >= FADE_FRAMES) {
                menu->state = MENU_RUN;
                menu->timer = 0;
            }
            break;
        case MENU_RUN:
            if (Ov016_ReadMenuInput(menu)) {
                if (data->friendsChanged == 0) {
                    menu->state = MENU_FADE_OUT;
                } else {
                    Ov016_OpenDialog(&gOv016_Dialog, DIALOG_NO_BUTTON, func_0202c06c(TEXT_SAVING));
                }
                menu->timer = 0;
            }
            break;
        case MENU_FADE_OUT:
            menu->timer++;
            FADE_STEP(-menu->timer);
            if (menu->timer >= FADE_FRAMES) {
                done = 1;
            }
            break;
        }
    }
    return done;
}

/* Reads keys and buttons for the page, and comes back from the others; returns 1 when the scene
 * has to end. */
int Ov016_ReadMenuInput(FriendMenu *menu) {
    switch (menu->page) {
    case PAGE_MENU:
        if (data_02104acc.held != 0) {
            if (data_02104acc.pressed & (KEY_UP | KEY_DOWN)) {
                menu->choice = 1 - menu->choice;
                Ov016_DrawMenuHelp(menu);
                PLAY_SOUND(SOUND_CURSOR);
            } else if (data_02104acc.pressed & KEY_A) {
                return Ov016_DoMenuAction(menu, menu->choice + 1);
            } else if (data_02104acc.pressed & KEY_B) {
                return Ov016_DoMenuAction(menu, MENU_BACK);
            }
        } else {
            if (Ov016_IsReleaseInRect(&gOv016_MenuButtons[MENU_BACK])) {
                return Ov016_DoMenuAction(menu, MENU_BACK);
            }
            if (Ov016_IsReleaseInRect(&gOv016_MenuButtons[MENU_CODE_INPUT])) {
                return Ov016_DoMenuAction(menu, MENU_CODE_INPUT);
            }
            if (Ov016_IsReleaseInRect(&gOv016_MenuButtons[MENU_ROSTER])) {
                return Ov016_DoMenuAction(menu, MENU_ROSTER);
            }
        }
        break;
    case PAGE_CODE_INPUT:
        if (Ov016_UpdateCodeInput(&gOv016_CodeInput)) {
            Ov016_CloseCodeInput(&gOv016_CodeInput);
            Ov016_ClearPage(menu);
            Ov016_LoadMenuPage(menu);
            menu->page = PAGE_MENU;
        }
        break;
    case PAGE_ROSTER:
        if (Ov016_UpdateRoster(&gOv016_Roster)) {
            Ov016_CloseRoster(&gOv016_Roster);
            menu->page = PAGE_MENU;
            Ov016_ClearPage(menu);
            Ov016_LoadMenuPage(menu);
        }
        break;
    }
    return 0;
}
