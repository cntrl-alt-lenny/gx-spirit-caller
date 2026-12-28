/* strcmp on unsigned bytes. When both texts are equally far from a word boundary it compares word by
 * word, and byte by byte again from the first word that differs or may hold the NUL. */
#include <nitro/types.h>

#define BYTE_HIGH_BITS 0x80808080
#define MINUS_ONE_PER_BYTE 0xfefefeff /* adding it is subtracting 0x01010101 */

int strcmp(const u8 *left, const u8 *right) {
    u32 c, other;
    int diff;
    u32 offset;

    c = *left;
    diff = c - *right;
    if (diff) {
        return diff;
    }
    offset = (u32)left & 3;
    if (((u32)right & 3) == offset) {
        if (offset) {
            if (!c) {
                return 0;
            }
            offset = 3 - offset;
            while (offset) {
                c = *++left;
                diff = c - *++right;
                if (diff) {
                    return diff;
                }
                if (!c) {
                    return 0;
                }
                -- offset;
            }
            ++ left;
            ++right;
        }
        c = *(const u32 *)left;
        other = *(const u32 *)right;
        if ((c + MINUS_ONE_PER_BYTE) & ~c & BYTE_HIGH_BITS) {
            goto byte_compare;
        }
        while (c == other) {
            left += 4;
            right += 4;
            c = *(const u32 *)left;
            other = *(const u32 *)right;
            if ((c + MINUS_ONE_PER_BYTE) & BYTE_HIGH_BITS) {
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
