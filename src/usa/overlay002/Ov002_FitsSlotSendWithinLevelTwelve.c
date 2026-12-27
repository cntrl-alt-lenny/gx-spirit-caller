#include "../game/ov002_duel.h"

extern int func_ov002_021c22cc(int player, int index);
extern int Ov002_GetSlotLevel(int player, int slot);

struct Card2d38 {
    u16 pad0;
    u16 side : 1;
    u16 _pad : 15;
    char pad4[8];
    u16 cost;
};

int Ov002_FitsSlotSendWithinLevelTwelve(struct Card2d38 *card, int player, int idx)
{
    Ov002CardWord *slot;
    int v;

    if (card->side != player) {
        return 0;
    }
    if (idx >= 5) {
        return 0;
    }
    slot = &data_ov002_022cf08c.players[player & 1].slots[idx].card;
    if (slot->id == 0) {
        return 0;
    }
    if (func_ov002_021c22cc(player, idx) == 0) {
        return 0;
    }
    v = Ov002_GetSlotLevel(player, idx);
    if (v == 0) {
        return 0;
    }
    return (v + card->cost) < 13;
}
