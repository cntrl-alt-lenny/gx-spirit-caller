/* MonsterPicture_SetWork: remembers the object at 0x8 of gCardData and clears it (4 bytes). */
#include <nitro/mi.h>

extern char gCardData[];

void MonsterPicture_SetWork(void *a0) {
    *(void **)(gCardData + 8) = a0;
    Fill32(0, a0, 4);
}
