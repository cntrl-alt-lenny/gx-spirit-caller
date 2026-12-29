/* The depth register takes bits 9 to 23. */

#include "../game/display_load.h"

void G3X_SetOneDotDepth(int arg) {
    *(volatile unsigned short *)0x04000610 = (arg >> 9) & 0x7fff;
}
