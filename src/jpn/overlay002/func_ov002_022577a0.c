/* func_ov002_022577a0: reset CE288->f_5c0, then for each player (0,1) and
 * each slot index (0..10), skip if the packed (u8)player|((u8)idx<<8) equals
 * target, skip if the slot's flags bit 2 is set, otherwise invoke the callback
 * fn(self, player, idx) and count nonzero results. Returns the count. */
#include "../game/ov002_duel.h"
#include "ov002_core.h"

typedef int (*Callback02257888)(void *self, int player, int idx);

int func_ov002_022577a0(void *self, Callback02257888 fn, int target) {
    int count = 0;
    int player;

    CE288->f_5c0 = 0;

    player = 0;
    do {
        int idx = 0;
        do {
            unsigned short packed = (unsigned char)player | ((unsigned char)idx << 8);
            if (target != packed) {
                if (((data_ov002_022cf08c.players[player & 1].slots[idx].flags >> 2) & 1) == 0) {
                    if (fn(self, player, idx) != 0) {
                        count++;
                    }
                }
            }
            idx++;
        } while (idx <= 10);
        player++;
    } while (player < 2);

    return count;
}
