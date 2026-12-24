#include "ov004_wifi_task.h"

#define PART_DIGITS 4
/* The twelve powers of ten, from the highest; the last four build each part. */
extern u64 gOv004_FriendCodeDigits[12];

/* A friend code is shown as three numbers of four digits. */
void Ov004_SplitFriendCode(u32 *parts, u64 code) {
    u32 digit, part, place;
    u32 value;

    if (code >= 1000000000000ULL) {
        code = 999999999999ULL;
    }
    place = 0;
    for (part = 0; part < 3; part++) {
        parts[part] = 0;
        for (digit = 0; digit < PART_DIGITS; digit++) {
            value = 0;
            while (code >= gOv004_FriendCodeDigits[place]) {
                value += gOv004_FriendCodeDigits[digit + 8];
                code -= gOv004_FriendCodeDigits[place];
            }
            parts[part] += value;
            place++;
        }
    }
}
