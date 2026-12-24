#include "../game/ov002_duel.h"

extern int func_ov002_0223de48(void *self, int a, int *out);
extern int func_ov002_02257564(int arg0, int arg1, int arg2);
extern int func_ov002_021bbe70(int arg0);
extern void func_ov002_021d58dc(int arg0, int arg1, unsigned short arg2, int arg3, unsigned short arg4);
extern int func_ov002_021b3dec(int arg0, int arg1, int arg2);
extern int func_ov002_021b4040(int arg0, int arg1, int arg2);
extern void func_ov002_021d5a90(int arg0, int arg1, int arg2, int arg3);
extern void func_ov002_021e267c(int player, int a, int b, int c);

int func_ov002_02233fa0(unsigned short *self) {
    int out;
    if (func_ov002_0223de48(self, 0, &out)) {
        int p = out & 0xff;
        int i = ((unsigned short)out >> 8) & 0xff;
        if (func_ov002_02257564((int)self, p, i)) {
            Ov002Slot *slot = data_ov002_022cf08c.players[p & 1].slots;
            int v = slot[i].card.index * 2 + slot[i].card.player;
            func_ov002_021d58dc(p, i, *self, 2, (unsigned short)func_ov002_021bbe70(p));
            if (func_ov002_021b3dec(p, 11, 0x195b)) {
                if (v != func_ov002_021b4040(p, 11, 0x195b)) {
                    func_ov002_021d5a90(p, 11, *self, 1);
                    func_ov002_021e267c(p, *self, 1, 0);
                }
            } else {
                func_ov002_021e267c(p, *self, 1, (unsigned short)v);
            }
        }
    }
    return 0;
}
