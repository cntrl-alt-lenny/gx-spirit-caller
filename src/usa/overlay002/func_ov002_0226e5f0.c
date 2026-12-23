#include "../game/ov002_duel.h"

extern int func_ov002_021ca1d8(int a);
extern int func_ov002_021ca5b8(int a, int b);
extern int func_ov002_021b3dec(int a, int b, int c);
extern int func_ov002_021c920c();
extern int func_ov002_021bc538(int a);
extern int func_ov002_02253600(void *self, int a, int b);
int func_ov002_0226e5f0(int player, int card) {
    int i;
    int one;
    int two;
    Ov002Slot *slot;
    if (func_ov002_021ca1d8(player) == 0) return 0;
    if (func_ov002_021ca5b8(player, player) == 0) return 0;
    if (func_ov002_021b3dec(player, 11, 0x14a0) != 0) {
        slot = data_ov002_022cf08c.players[player & 1].slots;
        one = 0; two = 0;
        for (i = 0; i < 5; i++, slot++) {
            if (slot->card.id != 0) {
                switch (func_ov002_021c920c(player, i)) {
                case 1: one = 1; break;
                case 2: two = 1; break;
                }
            }
        }
        return one != 0 && two != 0;
    } else {
        if (func_ov002_021bc538(player) != 0) {
            if (func_ov002_02253600((void *)player, card, 0) > 0 && func_ov002_02253600((void *)player, card, 1) > 0) return 1;
            return 0;
        }
        return 0;
    }
}
