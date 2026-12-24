#include "../game/ov006_core.h"

/* In the wide digits of Shift-JIS. */
int Ov006_PrintWideNumber(void *unused, u8 *out, int number) {
    int digits[16];
    int rest = number >= 0 ? number : -number;
    int count = 0;
    int sign = (number < 0);
    int i;

    do {
        digits[count++] = rest % 10;
        rest /= 10;
    } while (rest > 0 && count < 16);
    if (number < 0) {
        *(u16 *)out = gOv006_LetterTables[WIDE_DIGITS][WIDE_MINUS];
    }
    i = 0;
    if (count > 0) {
        const u16 *letters = gOv006_LetterTables[WIDE_DIGITS];

        do {
            int digit = digits[count - 1 - i];

            *(u16 *)(out + (i + sign) * 2) = letters[digit];
            i++;
        } while (i < count);
    }
    out[(count + sign) * 2] = 0;
    return 1;
}
