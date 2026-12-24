#include "../game/ov006_core.h"

/* Letters in Shift-JIS, which has the high byte first. */
int Ov006_CompareLetters(const void *a, const void *b) {
    int letterB = *(const u16 *)b;
    int letterA = *(const u16 *)a;
    int swappedB = ((letterB >> 8) & 0xff) | ((u8)letterB << 8);
    int swappedA = ((letterA >> 8) & 0xff) | ((u8)letterA << 8);

    return (u16)swappedA - (u16)swappedB;
}
