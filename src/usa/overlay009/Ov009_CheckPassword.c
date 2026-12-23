#include "../game/ov009_core.h"

#define PASSWORD_CREDITS 44323104
#define SOUND_PASSWORD 0x98             /* SEQARC_GX2_PASSWORD in sound_data.sdat */

extern int func_0202b6f8(int password);     /* the card in /bin/CARD_Pass.bin, or -1 */
extern u16 data_0210586c[];                 /* a part of the saved game */

/* The "OK" key: looks for the card and its price, and starts the check that the player sees.
 * Returns 1 when the credits follow. */
int Ov009_CheckPassword(Keypad *keypad) {
    u32 digits = keypad->digits;
    int password = 0;
    int factor = 1;
    int i;

    keypad->card = -1;
    keypad->timer = 0;
    for (i = 0; i < DIGITS; i++) {
        int digit = digits & 15;

        if (digit == NO_DIGIT) {
            func_020371b8(SOUND_UNABLE, -1, 0, 1);
            return 0;
        }
        password += digit * factor;
        factor *= 10;
        digits >>= 4;
    }
    func_020371b8(SOUND_DECIDE, -1, 0, 1);
    if (password == PASSWORD_CREDITS && data_02104e6c.chapter >= 45) {
        func_020221e0(SHARED_FLAGS, func_020221f8(SHARED_FLAGS) | SHARED_FLAG_END);
        data_02103fcc.creditsByPassword = 1;
        return 1;
    }
    keypad->card = func_0202b6f8(password);
    keypad->price = 0;
    if (keypad->card > 0 && Ov009_IsCardAvailable(keypad, keypad->card) != 0) {
        keypad->price = Ov009_GetCardPrice(keypad, keypad->card);
        if (((data_02104e6c.looks & LOOKS_SPIRIT) >> LOOKS_SPIRIT_SHIFT) == 13) {
            int discount = 0;           /* per cent */

            switch (data_0210586c[0x70]) {
            case 0:
                discount = 4;
                break;
            case 1:
                discount = 9;
                break;
            case 2:
                discount = 15;
                break;
            }
            keypad->price = keypad->price * (100 - discount) / 100;
        }
    }
    keypad->step = STEP_CHECK;
    Ov009_OpenDialog(&gOv009_Dialog, DIALOG_CHECKING);
    gOv009_Display.state = DISPLAY_CHECKING;
    gOv009_Display.timer = 0;
    func_020371b8(SOUND_PASSWORD, -1, 0, 1);
    return 0;
}
