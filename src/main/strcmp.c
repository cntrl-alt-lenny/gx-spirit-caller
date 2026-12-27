#include <nitro/types.h>

int strcmp(const u8 *left, const u8 *right) {
    u32 c, d;
    int diff;
    u32 n;

    c = *left;
    diff = c - *right;
    if (diff) {
        return diff;
    }
    n = (u32)left & 3;
    if (((u32)right & 3) == n) {
        if (n) {
            if (!c) {
                return 0;
            }
            n = 3 - n;
            while (n) {
                c = *++left;
                diff = c - *++right;
                if (diff) {
                    return diff;
                }
                if (!c) {
                    return 0;
                }
                -- n;
            }
            ++ left;
            ++right;
        }
        c = *(const u32 *)left;
        d = *(const u32 *)right;
        if ((c + 0xfefefeff) & ~c & 0x80808080) {
            goto byte_compare;
        }
        while (c == d) {
            left += 4;
            right += 4;
            c = *(const u32 *)left;
            d = *(const u32 *)right;
            if ((c + 0xfefefeff) & 0x80808080) {
                goto byte_compare;
            }
        }
        -- left;
        --right;
        goto byte_advance;
    byte_compare:
        c = *left;
        diff = c - *right;
        if (diff) {
            return diff;
        }
    }
byte_advance:
    if (!c) {
        return 0;
    }
    do {
        c = *++left;
        diff = c - *++right;
        if (diff) {
            return diff;
        }
    } while (c);
    return 0;
}
