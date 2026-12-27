#include "../game/ov002_turn.h"
#include "../game/ov002_battle.h"
#include "game/card_ids.h"

extern int Ov002_SlotHasEffect(int player, int slot, int effectId);
extern void Ov002_QueueShowCardEffect(int player, int cardId);
extern void Ov002_QueueRemoveSlotEffect(int player, int slot, int effect, int all);
extern int Ov002_QueueLoseLifePointsByEffect(int side, int amount, int check, int card);

int Ov002_EndPhaseRoyalWritOfTaxation(int turnPlayer) {
    if (Ov002_SlotHasEffect(turnPlayer, PLAYER_EFFECTS, ROYAL_WRIT_OF_TAXATION) == 0) {
        return 1;
    }
    Ov002_QueueShowCardEffect(turnPlayer, ROYAL_WRIT_OF_TAXATION);
    Ov002_QueueRemoveSlotEffect(turnPlayer, PLAYER_EFFECTS, ROYAL_WRIT_OF_TAXATION, 0);
    Ov002_QueueLoseLifePointsByEffect(1 - turnPlayer, 1000, 1, ROYAL_WRIT_OF_TAXATION);
    return 0;
}
