/* PackText_SetWork: remembers the object at 0x4 of gCardData and clears it (12 bytes). */
#include <nitro/mi.h>

extern char gCardData[];

void PackText_SetWork(void *a0) {
    *(void **)(gCardData + 4) = a0;
    Fill32(0, a0, 12);
}
