#include "../game/ov009_core.h"

/* SEQARC_CARD_GET, SEQARC_GX2_PASSWORD, _OK and _BAD in sound_data.sdat */
enum {
    SOUND_CARD_GET = 0x5f, SOUND_PASSWORD = 0x98, SOUND_PASSWORD_OK, SOUND_PASSWORD_BAD
};

/* Writes the digit of the chosen key and goes on to the next one. */
static inline void typeDigit(Keypad *keypad) {
    keypad->digits &= ~(0xf << (keypad->position * 4));
    keypad->digits |= Ov009_GetKeyCode(keypad) << (keypad->position * 4);
    if (keypad->position > 0) {
        keypad->position--;
    }
}

/* Does what the chosen key says. Used twice, for the A button and for the pen. */
#define PRESS_KEY(keypad) \
    switch ((keypad)->row) { \
    case 3: \
        if ((keypad)->column > 0) { \
            Sound_PlayEffect(SOUND_DECIDE, -1, 0, 1); \
            typeDigit(keypad); \
        } else { \
            Sound_PlayEffect(SOUND_UNABLE, -1, 0, 1); \
        } \
        break; \
    case 2: \
        Sound_PlayEffect(SOUND_DECIDE, -1, 0, 1); \
        if ((keypad)->column > 0) { \
            typeDigit(keypad); \
        } else { \
            (keypad)->digits = -1; \
            (keypad)->position = DIGITS - 1; \
        } \
        break; \
    case 1: \
        if ((keypad)->column > 0) { \
            Sound_PlayEffect(SOUND_DECIDE, -1, 0, 1); \
            typeDigit(keypad); \
        } else { \
            return Ov009_SubmitPassword(keypad); \
        } \
        break; \
    case 0: \
        switch ((keypad)->column) { \
        case 1: \
            Sound_PlayEffect(SOUND_DECIDE, -1, 0, 1); \
            typeDigit(keypad); \
            break; \
        case 2: \
            Sound_PlayEffect(SOUND_CURSOR, -1, 0, 1); \
            if ((keypad)->position < DIGITS - 1) { \
                (keypad)->position++; \
            } \
            break; \
        case 3: \
            Sound_PlayEffect(SOUND_CURSOR, -1, 0, 1); \
            if ((keypad)->position > 0) { \
                (keypad)->position--; \
            } \
            break; \
        case 0: \
            return Ov009_SubmitPassword(keypad); \
        } \
        break; \
    }

static inline void endScripts(void) {
    Script_SetSharedValue(SHARED_FLAGS, Script_GetSharedValue(SHARED_FLAGS) | SHARED_FLAG_END);
}

/* The keypad: typing, checking, the result, and back to typing. */
int Ov009_RunKeypad(Keypad *keypad) {
    u16 repeated = gKeys.repeated;

    switch (keypad->step) {
    case STEP_TYPE:
        if (gKeys.held != 0) {
            u16 pressed = gKeys.pressed;

            if (pressed & KEY_A) {
                keypad->besideKeys = 0;
                PRESS_KEY(keypad)
            } else if (repeated & KEY_L) {
                if (keypad->position < DIGITS - 1) {
                    keypad->position++;
                    Sound_PlayEffect(SOUND_CURSOR, -1, 0, 1);
                }
            } else if (repeated & KEY_R) {
                if (keypad->position > 0) {
                    keypad->position--;
                    Sound_PlayEffect(SOUND_CURSOR, -1, 0, 1);
                }
            } else if (pressed & KEY_B) {
                if (keypad->position == DIGITS - 1) {
                    Sound_PlayEffect(SOUND_RETURN, -1, 0, 1);
                    endScripts();
                    return 1;
                } else {
                    Sound_PlayEffect(SOUND_UNABLE, -1, 0, 1);
                    keypad->position++;
                }
            } else if (repeated & KEY_LEFT) {
                Sound_PlayEffect(SOUND_CURSOR, -1, 0, 1);
                if (--keypad->column < 0) {
                    keypad->column = 3;
                }
            } else if (repeated & KEY_RIGHT) {
                Sound_PlayEffect(SOUND_CURSOR, -1, 0, 1);
                if (++keypad->column >= 4) {
                    keypad->column = 0;
                }
            } else if (repeated & KEY_UP) {
                Sound_PlayEffect(SOUND_CURSOR, -1, 0, 1);
                if (++keypad->row >= 4) {
                    keypad->row = 0;
                }
            } else if (repeated & KEY_DOWN) {
                Sound_PlayEffect(SOUND_CURSOR, -1, 0, 1);
                if (--keypad->row < 0) {
                    keypad->row = 3;
                }
            }
        } else {
            if (Touch_IsHeldRaw() != 0) {
                Ov009_FindTouchedKey(keypad);
            }
            if (Ov009_IsButtonTouched(keypad, &gOv009_BackButton) != 0 && Touch_IsPressed() != 0) {
                Sound_PlayEffect(SOUND_RETURN, -1, 0, 1);
                endScripts();
                return 1;
            }
            /* The arrows repeat while the pen stays on them. */
            if (Ov009_IsButtonTouched(keypad, &gOv009_LeftButton) != 0) {
                keypad->timer++;
                if (keypad->timer >= 20) {
                    keypad->timer -= 6;
                    if (keypad->position < DIGITS - 1) {
                        keypad->position++;
                        Sound_PlayEffect(SOUND_CURSOR, -1, 0, 1);
                    }
                }
            }
            if (Ov009_IsButtonTouched(keypad, &gOv009_RightButton) != 0) {
                keypad->timer++;
                if (keypad->timer >= 20) {
                    keypad->timer -= 6;
                    if (keypad->position > 0) {
                        keypad->position--;
                        Sound_PlayEffect(SOUND_CURSOR, -1, 0, 1);
                    }
                }
            }
            if (Touch_IsReleased() != 0 && keypad->besideKeys == 0) {
                keypad->timer = 0;
                PRESS_KEY(keypad)
            }
        }
        break;
    case STEP_CHECK: {
        int isDialogGone = Ov009_UpdateDialog(&gOv009_Dialog);

        if (gOv009_Display.timer == 0x80) {
            Sound_PlayEffect(SOUND_PASSWORD, -1, 0, 1);
        }
        if (gOv009_Display.timer == 0x100) {
            if (keypad->price > 0) {
                gOv009_Display.state = DISPLAY_RIGHT;
                Sound_PlayEffect(SOUND_PASSWORD_OK, -1, 0, 1);
            } else {
                gOv009_Display.state = DISPLAY_WRONG;
                Sound_PlayEffect(SOUND_PASSWORD_BAD, -1, 0, 1);
            }
        }
        if (gOv009_Display.timer == 0x178) {
            gOv009_Dialog.finished = 1;
        }
        if (gOv009_Display.timer > 0x180 && isDialogGone != 0) {
            if (keypad->price > 0) {
                Ov009_SetDisplayCardShown(&gOv009_Display, 1);
                Ov009_SetDisplayCard(&gOv009_Display, keypad->card, 1);
                Ov009_OpenDialog(&gOv009_Dialog, DIALOG_PRICE);
                Sound_PlayEffect(SOUND_CARD_GET, -1, 0, 1);
            } else {
                Ov009_OpenDialog(&gOv009_Dialog, DIALOG_NOT_AVAILABLE);
            }
            keypad->step = STEP_RESULT;
        }
        break;
    }
    case STEP_RESULT:
        if (CardText_HasMore() != 0 && Ov009_IsButtonTouched(keypad, &gOv009_PageButton) != 0
            && Touch_IsPressed() != 0) {
            CardText_TurnPage();
        }
        if (Ov009_UpdateDialog(&gOv009_Dialog) != 0) {
            keypad->step = STEP_AGAIN;
        }
        Ov009_DrawDialogCursor(&gOv009_Dialog);
        break;
    case STEP_AGAIN:
        if (Ov009_CloseDialog(&gOv009_Dialog) != 0) {
            gOv009_Display.timer = 0;
            gOv009_Display.state = DISPLAY_IDLE;
            Ov009_SetDisplayCardShown(&gOv009_Display, 0);
            if (gOv009_Dialog.answer != 0) {
                keypad->position = DIGITS - 1;
            }
            keypad->step = STEP_TYPE;
        }
        break;
    }
    return 0;
}
