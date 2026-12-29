#include "../game/sound_playback.h"
#include "../game/sound.h"

/* Looks a number up in gSound.sizeTable: groups of 32 numbers, each a base value (negative: an
 * empty group) followed, if not empty, by 32 halfword sizes (0xffff: none). With wantSize, returns
 * the number's size, -1 for none; else the base plus the sizes before it (of the first entry at
 * least). Returns -1 without a table or group. */
int Sound_GetTableValueOrAccumulatedOffset(int id, int wantSize) {
    int end;
    int number;
    int base;
    unsigned char *p;
    int i;
    int sum;

    p = (unsigned char *)gSound.sizeTable;
    if (p == 0) {
        return -1;
    }
    number = (unsigned short)id;
    end = 0;
    for (;;) {
        end += 32;
        base = *(int *)p;
        p += 4;
        if (end >= number) {
            break;
        }
        if (base >= 0) {
            p += 32 * sizeof(unsigned short);
        }
    }
    if (base < 0) {
        return -1;
    }
    if (wantSize != 0) {
        int size = ((unsigned short *)p)[number & 31];
        return size == 0xffff ? -1 : size;
    }
    sum = 0;
    i = 0;
    number &= 31;
    do {
        int size = ((unsigned short *)p)[i];
        i++;
        if (size != 0xffff) {
            sum += size;
        }
    } while (i < number);
    return base + sum;
}
