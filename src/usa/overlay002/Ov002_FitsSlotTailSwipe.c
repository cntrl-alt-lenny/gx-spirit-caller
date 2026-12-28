#include "../game/ov002_duel.h"
#include "../game/ov002_effect.h"

extern int Ov002_GetSlotLevel(int player, int slot);
extern int Ov002_FitsSlotOwnFaceUpTargetByTypeOrId(Ov002Effect *effect, int player, int slot);
extern int Ov002_CountFittingSlotsOf(Ov002Effect *effect, int player);

/* targets[2] of the effect keeps the level that an opposing monster must be below. */
int Ov002_FitsSlotTailSwipe(Ov002Effect *card, int player, int idx)
{
    int result;
    if (card->targets[2] != 0) {
        if (idx >= 5) return 0;
        if (player == card->player) return 0;
        if (gOv002_Duel.players[player & 1].slots[idx].card.id != 0) {
            if (gOv002_Duel.players[player & 1].slots[idx].active == 0 ||
                Ov002_GetSlotLevel(player, idx) < card->targets[2]) return 1;
            return 0;
        }
        return 0;
    }
    if (Ov002_FitsSlotOwnFaceUpTargetByTypeOrId(card, player, idx) != 0) {
        card->targets[2] = Ov002_GetSlotLevel(player, idx);
        result = Ov002_CountFittingSlotsOf(card, 1-player) > 0;
        card->targets[2] = 0;
        return result;
    }
    return 0;
}
