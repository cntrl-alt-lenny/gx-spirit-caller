#include "../game/ov002_duel.h"

extern int func_ov002_022574e0(void *player, int bit, int i);
extern int func_0202b854(unsigned int val);

int func_ov002_022917f0(char *player) {
    int i;
    for (i = 0; i <= 4; i++) {
        int bit0 = ((unsigned int)(*(unsigned short *)(player + 2) << 31)) >> 31;
        if (func_ov002_022574e0(player, bit0, i)) {
            unsigned int bit = (((unsigned int)(*(unsigned short *)(player + 2) << 31)) >> 31) & 1;
            unsigned int flags = data_ov002_022cf08c.players[bit].slots[i].flags;
            if (((flags >> 0x16) & 1) + ((flags >> 0x17) & 1)) {
                if (func_0202b854(data_ov002_022cf08c.players[bit].slots[i].card.id) <= 4) {
                    return 1;
                }
            }
        }
    }
    return 0;
}
