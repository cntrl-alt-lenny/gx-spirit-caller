/* Equally aligned strings can be compared a word at a time until a word differs
 * or may contain a null byte. */
#include <nitro/types.h>

#define BYTE_HIGH_BITS 0x80808080
#define MINUS_ONE_PER_BYTE 0xfefefeff /* adding it is subtracting 0x01010101 */

int strcmp(const u8 *left, const u8 *right) {
    u32 c, rightWord;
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
                --offset;
            }
            ++left;
            ++right;
        }
        c = *(const u32 *)left;
        rightWord = *(const u32 *)right;
        if ((c + MINUS_ONE_PER_BYTE) & ~c & BYTE_HIGH_BITS) {
            goto compareBytes;
        }
        while (c == rightWord) {
            left += 4;
            right += 4;
            c = *(const u32 *)left;
            rightWord = *(const u32 *)right;
            if ((c + MINUS_ONE_PER_BYTE) & BYTE_HIGH_BITS) {
                goto compareBytes;
            }
        }
        --left;
        --right;
        goto advanceBytes;
    compareBytes:
        c = *left;
        diff = c - *right;
        if (diff) {
            return diff;
        }
    }
advanceBytes:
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
