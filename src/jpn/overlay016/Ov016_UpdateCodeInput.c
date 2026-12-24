#include "../game/ov016_core.h"

/* Runs the page for a friend code: keys, buttons and the end; returns 1 when it is over. Without
 * an own code, or with that of another console, a dialog says so first. */
int Ov016_UpdateCodeInput(CodeInput *input) {
    SpriteFiles files;
    u32 planes;

    switch (input->state) {
    case INPUT_LOAD:
        files = gOv016_FcSitaFiles;
        Ov016_LoadSprites(&gOv016_Menu, &files);
        planes = (REG_DB_DISPCNT & PLANES_MASK) >> 8;
        REG_DB_DISPCNT = (REG_DB_DISPCNT & ~PLANES_MASK) | PLANES(planes | PLANE_BG2 | PLANE_OBJ);
        input->state = INPUT_RUN;
        if (DWC_CreateFriendKey(&data_02105a90) == 0) {
            Ov016_OpenDialog(&gOv016_Dialog, DIALOG_SECOND_LOOK | DIALOG_OK,
                func_0202c06c(TEXT_NO_OWN_CODE));
        } else if (DWC_CheckValidConsole(&data_02105a90) == 0) {
            Ov016_OpenDialog(&gOv016_Dialog, DIALOG_SECOND_LOOK | DIALOG_OK,
                func_0202c06c(TEXT_OTHER_CONSOLE));
        }
        break;
    case INPUT_RUN:
        if (input->friendAdded) {
            planes = (REG_DISPCNT & PLANES_MASK) >> 8;
            REG_DISPCNT = (REG_DISPCNT & ~PLANES_MASK) | PLANES(planes & ~PLANE_BG1);
            planes = (REG_DB_DISPCNT & PLANES_MASK) >> 8;
            REG_DB_DISPCNT = (REG_DB_DISPCNT & ~PLANES_MASK) | PLANES(planes & ~PLANE_OBJ);
            PLAY_SOUND(SOUND_RETURN);
            input->state = INPUT_DONE;
            return 0;
        }
        if (data_02104acc.held) {
            u16 keys = data_02104acc.pressed;

            if (keys & KEY_A) {
                return Ov016_PressCodeKey(input,
                    Ov016_GetKeyButton(input, Ov016_GetChosenKey(input)));
            } else if (keys & KEY_B) {
                /* One digit back; at the first one, back to the menu. */
                if (input->position == 0) {
                    return Ov016_PressCodeKey(input, BUTTON_BACK);
                }
                input->position--;
                PLAY_SOUND(SOUND_UNABLE);
            } else if (keys & KEY_R) {
                return Ov016_PressCodeKey(input, BUTTON_RIGHT);
            } else if (keys & KEY_L) {
                return Ov016_PressCodeKey(input, BUTTON_LEFT);
            } else if (keys & KEY_UP) {
                if (input->column < 3) {
                    if (--input->row < 0) {
                        input->row = 3;
                    }
                } else {
                    if (--input->row < 1) {
                        input->row = 2;
                    }
                }
                PLAY_SOUND(SOUND_CURSOR);
            } else if (keys & KEY_DOWN) {
                if (input->column < 3) {
                    if (++input->row > 3) {
                        input->row = 0;
                    }
                } else {
                    if (++input->row > 2) {
                        input->row = 1;
                    }
                }
                PLAY_SOUND(SOUND_CURSOR);
            } else if (keys & KEY_RIGHT) {
                if (input->row == 0) {
                    if (++input->column > 2) {
                        input->column = 0;
                    }
                } else if (input->row == 3) {
                    if (++input->column > 2) {
                        input->column = 3;
                        input->row = 2;
                    }
                } else {
                    if (++input->column > 3) {
                        input->column = 0;
                    }
                }
                PLAY_SOUND(SOUND_CURSOR);
            } else if (keys & KEY_LEFT) {
                if (input->row == 0) {
                    if (--input->column < 0) {
                        input->column = 2;
                    }
                } else if (input->row == 3) {
                    if (--input->column < 0) {
                        input->column = 3;
                        input->row = 2;
                    }
                } else {
                    if (--input->column < 0) {
                        input->column = 3;
                    }
                }
                PLAY_SOUND(SOUND_CURSOR);
            }
        } else {
            Ov016_FindTouchedCodeKey(input);
            if (Ov016_IsReleaseInRect(gOv016_CodeButtons)) {
                return Ov016_PressCodeKey(input, BUTTON_BACK);
            }
            if (Ov016_IsCodeKeyReleased(input)) {
                return Ov016_PressCodeKey(input,
                    Ov016_GetKeyButton(input, Ov016_GetChosenKey(input)));
            }
        }
        break;
    case INPUT_DONE:
        return 1;
    }
    return 0;
}
