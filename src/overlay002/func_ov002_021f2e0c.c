#include "game/ov002_duel.h"

struct Card { u16 pad0; u16 side:1; u16 rest:15; char pad4[8]; u16 cost; };
extern int func_ov002_021c84e0(int player, int slot);
extern int func_ov002_021f27b4(struct Card *, int, int);
extern int func_ov002_02257ab8(int a, int b);

int func_ov002_021f2e0c(struct Card *card, int player, int idx)
{
    int result;
    if (card->cost != 0) {
        if (idx >= 5) return 0;
        if (player == card->side) return 0;
        if (data_ov002_022cf16c.players[player & 1].slots[idx].card.id != 0) {
            if (data_ov002_022cf16c.players[player & 1].slots[idx].active == 0 ||
                func_ov002_021c84e0(player, idx) < card->cost) return 1;
            return 0;
        }
        return 0;
    }
    if (func_ov002_021f27b4(card, player, idx) != 0) {
        card->cost = func_ov002_021c84e0(player, idx);
        result = func_ov002_02257ab8((int)card, 1-player) > 0;
        card->cost = 0;
        return result;
    }
    return 0;
}
