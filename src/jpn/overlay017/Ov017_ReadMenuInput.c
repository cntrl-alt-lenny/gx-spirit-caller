#include "../game/ov017_core.h"

/* Reads the keys and the buttons, and runs the dialog or the list while one is open; returns 1
 * when the scene has to end. */
int Ov017_ReadMenuInput(ClosetMenu *menu) {
    if (gOv017_Dialog.visible != 0) {
        /* The dialog about a new title; after it the status appears. */
        if (Ov017_UpdateDialog(&gOv017_Dialog) != 0) {
            Ov017_CloseDialog(&gOv017_Dialog);
            data_02104e6c.newTitle = 0;
            Ov017_ShowStatus(menu);
        }
        return 0;
    }
    switch (menu->page) {
    case PAGE_STATUS: {
        u16 held = data_02104acc.held;

        if (held != 0) {
            u16 pressed = data_02104acc.pressed;

            if (pressed & KEY_RIGHT) {
                menu->button = menu->button + 1;
                if (menu->button > MENU_BACK) {
                    menu->button = 0;
                }
                PLAY_SOUND(SOUND_CURSOR);
            } else if (pressed & KEY_LEFT) {
                menu->button = menu->button - 1;
                if (menu->button < 0) {
                    menu->button = MENU_BACK;
                }
                PLAY_SOUND(SOUND_CURSOR);
            } else if (pressed & KEY_A) {
                return Ov017_PressMenuButton(menu);
            } else if (pressed & KEY_B) {
                PLAY_SOUND(SOUND_RETURN);
                return 1;
            }
        } else if (Ov017_IsReleaseInRect(&gOv017_ClothesButton + menu->button) != 0) {
            return Ov017_PressMenuButton(menu);
        }
        break;
    }
    case PAGE_LIST:
        switch (menu->timer) {
        case 0:
            if (Ov017_UpdateList(&gOv017_List) != 0) {
                menu->timer = menu->timer + 1;
            }
            break;
        case 1:
            if (Ov017_CloseList(&gOv017_List) != 0) {
                Ov017_ShowStatus(menu);
                menu->page = PAGE_STATUS;
                menu->timer = 0;
                menu->button = gOv017_List.kind;
            }
            break;
        }
        break;
    }
    return 0;
}
