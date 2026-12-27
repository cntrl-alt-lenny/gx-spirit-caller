#include "../game/ov002_duel.h"

struct Card { u16 pad0; u16 side:1; u16 rest:15; char pad4[8]; u16 cost; };
extern int Ov002_GetSlotLevel(int player, int slot);
extern int Ov002_FitsSlotOwnFaceUpTargetByTypeOrId(struct Card *effect, int player, int slot);
extern int Ov002_CountFittingSlotsOf(int effect, int player);

int Ov002_FitsSlotTailSwipe(struct Card *card, int player, int idx)
{
    int result;
    if (card->cost != 0) {
        if (idx >= 5) return 0;
        if (player == card->side) return 0;
        if (data_ov002_022cf08c.players[player & 1].slots[idx].card.id != 0) {
            if (data_ov002_022cf08c.players[player & 1].slots[idx].active == 0 ||
                Ov002_GetSlotLevel(player, idx) < card->cost) return 1;
            return 0;
        }
        return 0;
    }
    if (Ov002_FitsSlotOwnFaceUpTargetByTypeOrId(card, player, idx) != 0) {
        card->cost = Ov002_GetSlotLevel(player, idx);
        result = Ov002_CountFittingSlotsOf((int)card, 1-player) > 0;
        card->cost = 0;
        return result;
    }
    return 0;
}
