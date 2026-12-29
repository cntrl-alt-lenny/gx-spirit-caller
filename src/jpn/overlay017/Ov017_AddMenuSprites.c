#include "../game/ov017_core.h"

/* Adds the sprites of the lower screen: the dialog, the buttons or the list, the play time. A
 * button under the stylus becomes the chosen one. */
int Ov017_AddMenuSprites(ClosetMenu *menu) {
    int frame;
    Button *button;

    if (gOv017_Dialog.visible != 0) {
        Ov017_AddDialogSprites(&gOv017_Dialog);
    }
    button = &gOv017_BackButton.button;
    frame = 0;
    if (Ov017_IsTouchInRect(button) != 0) {
        if (gOv017_Dialog.visible == 0) {
            menu->button = MENU_BACK;
            frame = 1;
        }
    }
    Ov017_AddButtonSprite(menu, PDA_BACK, frame, button, -1, -1);

    switch (menu->page) {
    case PAGE_STATUS:
        button = &gOv017_ClothesButton;
        frame = 0;
        if (Ov017_IsTouchInRect(button) != 0) {
            if (gOv017_Dialog.visible == 0) {
                menu->button = CHOOSE_CLOTHES;
                frame = 1;
            }
        }
        Ov017_AddButtonSprite(menu, PDA_CLOTHES, frame, button, -1, -1);

        frame = 1;
        button = &gOv017_DiskButton;
        if (HIDES_DISK(gOv017_Player.clothes)) {
            frame = 0;              /* crossed out */
        } else if (Ov017_IsTouchInRect(button) != 0) {
            if (gOv017_Dialog.visible == 0) {
                menu->button = CHOOSE_DISK;
                frame = 2;
            }
        }
        Ov017_AddButtonSprite(menu, PDA_DISK, frame, button, -1, -1);

        button = &gOv017_SpiritButton;
        if (HAS_SPIRITS()) {
            frame = 0;
            if (Ov017_IsTouchInRect(button) != 0) {
                if (gOv017_Dialog.visible == 0) {
                    menu->button = CHOOSE_SPIRIT;
                    frame = 1;
                }
            }
            Ov017_AddButtonSprite(menu, PDA_SPIRIT, frame, button, -1, -1);
        } else {
            Ov017_AddButtonSprite(menu, PDA_NO_SPIRIT, frame, button, -1, -1);
        }

        button = &gOv017_TitleButton;
        frame = 0;
        if (Ov017_IsTouchInRect(button) != 0) {
            if (gOv017_Dialog.visible == 0) {
                menu->button = CHOOSE_TITLE;
                frame = 1;
            }
        }
        Ov017_AddButtonSprite(menu, PDA_TITLE, frame, button, -1, -1);

        if (gOv017_Dialog.visible == 0) {
            Ov017_AddButtonSprite(menu, PDA_BUTTON_FRAME, -1, &gOv017_ClothesButton + menu->button,
                -1, -1);
        }
        break;
    case PAGE_LIST:
        if (menu->timer == 0) {
            Ov017_AddListSprites(&gOv017_List);
        }
        break;
    }
    Ov017_AddPlayTimeSprites(menu, 248, 148);
    return 1;
}
