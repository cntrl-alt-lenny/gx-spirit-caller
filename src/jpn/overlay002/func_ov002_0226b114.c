/* func_ov002_0226b114: masked-halfword tail-call. */
#include "../game/ov002_duel.h"

extern void func_ov002_0226ac08(int arg0, int arg1, unsigned short arg2, unsigned short arg3);

void func_ov002_0226b114(unsigned int arg) {
    func_ov002_0226ac08(data_ov002_022cf08c.turnPlayer, 0x14, arg & 0xffffu, 0);
}
