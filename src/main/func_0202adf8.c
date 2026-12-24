/* func_0202adf8: remembers the object at 0x0 of data_0219a93c and clears it (60 bytes).
 * It returns nothing, but it is an int: Ov017_InitCloset and overlay 10's ov010_puzzles.c do not
 * match when it is declared void. */
#include <nitro/mi.h>

extern char data_0219a93c[];

int func_0202adf8(void *a0) {
    *(void **)data_0219a93c = a0;
    Fill32(0, a0, 60);
}
