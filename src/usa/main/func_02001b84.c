/* func_02001b84: call(2) + Fill32(0, data_02102c24, 0x48). */

#include <nitro/mi.h>

extern int  func_020068d8(int x);
extern char data_02102c24[];

void func_02001b84(void) {
    func_020068d8(2);
    Fill32(0, data_02102c24, 0x48);
}
