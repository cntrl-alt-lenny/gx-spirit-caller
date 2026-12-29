#include "game/ov002_extra_cards.h"
#include "../game/ov002_duel.h"
#include "../game/ov002_effect.h"
#include "../game/ov002_activation.h"
#include "../game/ov002_field_counts.h"

int Ov002_CanActivateLightOfJudgment(Ov002Effect *p, Ov002Effect *b) {
    if (Ov002_CountFaceUpCards(THE_SANCTUARY_IN_THE_SKY) == 0) {
        return 0;
    }
    if (Ov002_CanActivateWithListableOtherHandCard(p, b) != 0) {
        int player = (1 - p->player) & 1;
        if ((int)gOv002_Duel.players[player].handCount != 0) {
            return 2;
        }
        return 1;
    }
    return 0;
}
