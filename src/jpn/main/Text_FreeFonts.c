/* Text_FreeFonts: call(2) + Fill32(0, data_02102c24, 0x48). */

#include <nitro/mi.h>

extern void Memory_FreeGroup(int x);
extern char data_02102c24[];

void Text_FreeFonts(void) {
    Memory_FreeGroup(2);
    Fill32(0, data_02102c24, 0x48);
}
