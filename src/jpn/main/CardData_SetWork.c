/* CardData_SetWork: remembers the object at 0x0 of gCardData and clears it (60 bytes).
 * It returns nothing, but it is an int: Ov017_InitCloset and overlay 10's ov010_puzzles.c do not
 * match when it is declared void. */
#include <nitro/mi.h>

extern char gCardData[];

int CardData_SetWork(void *a0) {
    *(void **)gCardData = a0;
    Fill32(0, a0, 60);
}
