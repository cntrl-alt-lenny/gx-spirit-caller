#include "../game/ov016_core.h"

/* Splits a friend code into three numbers of four digits, the last ones first. */
void Ov016_SplitFriendCode(u16 *groups, u32 low, u32 high) {
    u64 rest = ((u64)high << 32) | low;
    u16 group = 0;
    u16 power = 1;
    int i;

    for (i = 0; i < CODE_DIGITS; i++) {
        u64 digit = rest % 10;

        group += digit * power;
        rest = rest / 10;
        power *= 10;
        if (i % 4 == 3) {
            *groups++ = group;
            group = 0;
            power = 1;
        }
    }
}
