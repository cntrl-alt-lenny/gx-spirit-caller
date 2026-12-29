#include "../game/sound_playback.h"
#include "../game/sound_state.h"

/* Each group has a base offset followed by 32 sizes unless the base is negative.
 * A size of 0xffff means absent. The offset sums preceding sizes, always including
 * the first size if present. Return -1 for a missing table, group or requested size. */
int Sound_GetVowSizeOrOffset(int id, int wantSize) {
    int end;
    int number;
    int base;
    unsigned char *p;
    int i;
    int sum;

    p = (unsigned char *)gSound.vowTable;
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
