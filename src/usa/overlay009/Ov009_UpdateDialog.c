#include "../game/ov009_core.h"

extern void Card_Give(int id, int count);     /* adds cards to those of the player */
extern void Card_SetPasswordMark(int card, int enabled); /* sets bit 6 of the card in the saved game */
extern char gSave_PasswordCardsBought[];             /* saved: how many cards were bought here */
extern char gSave_PasswordPointsSpent[];             /* saved: the DP they cost */

enum { TITLE_CARDS_BOUGHT = 2, TITLE_MONEY_SPENT };

#define SLIDE_OFFSET(dialog, distance) \
    SCROLL_Y((dialog)->height - (distance) * (dialog)->slide / DIALOG_SLIDE_FRAMES)

#define ADD_TO_COUNT(name, number) \
    { \
        u16 *counter = (u16 *)(name); \
        u16 sum = *counter + (number); \
        *counter = sum; \
    }

/* Pays for the card and gives it to the player. */
static inline void buyCard(void) {
    gSave.points -= gOv009_Keypad.price;
    Card_Give(Ov009_GetDisplayCard(&gOv009_Display), 1);
    Card_SetPasswordMark(Ov009_GetDisplayCard(&gOv009_Display), 1);
    ADD_TO_COUNT(gSave_PasswordCardsBought, 1)
    if (*(u16 *)gSave_PasswordCardsBought >= 10) {
        PlayerTitle_Unlock(TITLE_CARDS_BOUGHT);
    }
    ADD_TO_COUNT(gSave_PasswordPointsSpent, gOv009_Keypad.price)
    if (*(u16 *)gSave_PasswordPointsSpent >= 10000) {
        PlayerTitle_Unlock(TITLE_MONEY_SPENT);
    }
}

/* Slides the dialog in, waits for a button, and slides it out. After a purchase the dialog comes
 * back once more to say so. */
int Ov009_UpdateDialog(Dialog *dialog) {
    int x, y;
    int top = (192 - dialog->height) / 2 - 8;
    int distance = dialog->height + (192 - dialog->height) / 2 - 8;
    u16 keys = gKeys.pressed;

    switch (dialog->phase) {
    case DIALOG_SLIDES_IN:
        dialog->slide++;
        REG_DB_BG0OFS = SLIDE_OFFSET(dialog, distance);
        REG_DB_BG1OFS = SLIDE_OFFSET(dialog, distance);
        if (dialog->slide >= DIALOG_SLIDE_FRAMES) {
            dialog->phase = DIALOG_WAITS;
        }
        break;
    case DIALOG_WAITS:
        if (keys != 0) {
            switch (dialog->type) {
            case DIALOG_OK:
                if (keys & (KEY_A | KEY_B)) {
                    dialog->answer = 0;
                    dialog->phase = DIALOG_SLIDES_OUT;
                    Sound_PlayEffect(SOUND_DECIDE, -1, 0, 1);
                }
                break;
            case DIALOG_YES_NO:
                if (keys & KEY_A) {
                    Sound_PlayEffect(SOUND_DECIDE, -1, 0, 1);
                    dialog->answer = 1 - dialog->choice;
                    dialog->phase = DIALOG_SLIDES_OUT;
                    if (dialog->answer != 0) {
                        buyCard();
                    }
                } else if (keys & KEY_B) {
                    Sound_PlayEffect(SOUND_UNABLE, -1, 0, 1);
                    dialog->choice = CHOICE_NO;
                    dialog->answer = 1 - dialog->choice;
                    dialog->phase = DIALOG_SLIDES_OUT;
                } else if (keys & (KEY_LEFT | KEY_RIGHT)) {
                    Sound_PlayEffect(SOUND_CURSOR, -1, 0, 1);
                    dialog->choice = 1 - dialog->choice;
                }
                break;
            }
        } else {
            switch (dialog->type) {
            case DIALOG_OK: {
                int buttonTop = dialog->buttonY + top + 5;

                Touch_GetReleasePoint(&x, &y);
                if (IS_ON_DIALOG_BUTTON(x, y, OK_X, buttonTop)) {
                    dialog->touched = 1;
                } else {
                    dialog->touched = 0;
                }
                if (Touch_IsReleased() != 0 && dialog->touched != 0) {
                    Sound_PlayEffect(SOUND_DECIDE, -1, 0, 1);
                    dialog->answer = 0;
                    dialog->phase = DIALOG_SLIDES_OUT;
                }
                break;
            }
            case DIALOG_YES_NO: {
                int buttonTop = dialog->buttonY + top + 5;

                Touch_GetPoint(&x, &y);
                if (IS_ON_DIALOG_BUTTON(x, y, YES_X, buttonTop)) {
                    dialog->touched = 1;
                    dialog->choice = CHOICE_YES;
                } else if (IS_ON_DIALOG_BUTTON(x, y, NO_X, buttonTop)) {
                    dialog->touched = 1;
                    dialog->choice = CHOICE_NO;
                } else {
                    dialog->touched = 0;
                }
                if (Touch_IsReleased() != 0 && dialog->touched != 0) {
                    Sound_PlayEffect(SOUND_DECIDE, -1, 0, 1);
                    dialog->answer = 1 - dialog->choice;
                    dialog->phase = DIALOG_SLIDES_OUT;
                    if (dialog->answer != 0) {
                        buyCard();
                    }
                }
                break;
            }
            case DIALOG_NO_BUTTON:
                if (dialog->finished != 0) {
                    dialog->phase = DIALOG_SLIDES_OUT;
                }
                break;
            }
        }
        break;
    case DIALOG_SLIDES_OUT:
        dialog->slide--;
        REG_DB_BG0OFS = SLIDE_OFFSET(dialog, distance);
        REG_DB_BG1OFS = SLIDE_OFFSET(dialog, distance);
        if (dialog->slide <= 0) {
            if (dialog->type == DIALOG_YES_NO && dialog->answer == 1) {
                Ov009_OpenDialog(dialog, DIALOG_ACQUIRED);
                return 0;
            }
            dialog->phase = DIALOG_SLIDES_IN;
            dialog->slide = 0;
            return 1;
        }
        break;
    }
    return 0;
}
