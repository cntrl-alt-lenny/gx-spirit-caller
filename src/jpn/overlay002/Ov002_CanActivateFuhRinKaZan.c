#include "game/ov002_effect_cards.h"
#include "../game/ov002_chain.h"
#include "../game/ov002_field_counts.h"
#include "../game/ov002_target_monster.h"
#include "../game/ov002_target_slot.h"

int Ov002_CanActivateFuhRinKaZan(Ov002Effect *effect) {
    if (!Ov002_CountFaceUpMonstersOfAttribute(effect->player, 3) &&
            !Ov002_CountFaceUpMonstersOfAttribute(1 - effect->player, 3)) {
        return 0;
    }
    if (!Ov002_CountFaceUpMonstersOfAttribute(effect->player, 4) &&
            !Ov002_CountFaceUpMonstersOfAttribute(1 - effect->player, 4)) {
        return 0;
    }
    if (!Ov002_CountFaceUpMonstersOfAttribute(effect->player, 5) &&
            !Ov002_CountFaceUpMonstersOfAttribute(1 - effect->player, 5)) {
        return 0;
    }
    if (!Ov002_CountFaceUpMonstersOfAttribute(effect->player, 6) &&
            !Ov002_CountFaceUpMonstersOfAttribute(1 - effect->player, 6)) {
        return 0;
    }
    if (Ov002_CountSlotsWhere(effect, (Ov002SlotTest)Ov002_FitsSlotDestroyOpposingMonsters)) {
        return 1;
    }
    if (Ov002_CountSlotsWhere(effect, (Ov002SlotTest)Ov002_FitsSlotDestroyOpposingSpellTraps)) {
        return 1;
    }
    {
        int player = effect->player;
        int other = 1 - player;

        if (DUEL.players[other & 1].handCount) {
            return 1;
        }
        if (DUEL.players[player & 1].deckCount >= 2) {
            if (DUEL.phase == 0 ||
                    Ov002_CountActiveCardsOf(other, PROTECTOR_OF_THE_SANCTUARY, -1) == 0) {
                return 1;
            }
        }
    }
    return 0;
}
