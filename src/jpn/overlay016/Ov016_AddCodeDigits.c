#include "../game/ov016_core.h"

#define FRAME_NO_DIGIT 22

/* Adds the twelve digits of the player's own code or, further down, of the one being typed. They
 * go from right to left, in groups of four. */
void Ov016_AddCodeDigits(CodeInput *input, int isEntered, u64 code) {
    int y = isEntered ? 134 : 64;
    int i;

    for (i = 0; i < CODE_DIGITS; i++) {
        int digit = code & 15;
        int group = i / 4;

        code >>= 4;
        if (digit < 10) {
            Ov016_AddCodeSpriteAt(input, 0, digit * 2, CODE_DIGIT_X(i, group), y, 1, 0);
        } else {
            Ov016_AddCodeSpriteAt(input, 0, FRAME_NO_DIGIT, CODE_DIGIT_X(i, group), y, 1, 0);
        }
    }
}
