#include "../game/ov002_player_fields.h"
#include "game/ov002_areas.h"
#include "../game/ov002_ai.h"
#include "game/ov002_decision_cards.h"
#include "../game/ov002_card_search.h"
#include "../game/ov002_field_counts.h"
#include "../game/ov002_prediction.h"

int Ov002_AiUsesFiendsSanctuary(Ov002Effect *effect) {
    if (Ov002_CountMonsters(effect->player) >= 2) {
        if (Ov002_CountInHand(effect->player, RAVIEL_LORD_OF_PHANTASMS) != 0) {
            return 1;
        }
    }
    int flags = (int)gOv002_Duel.players[effect->player & 1].slots[PLAYER_EFFECTS].flags;

    if ((((unsigned int)flags >> 17) & 1) == 0) {
        if (Ov002_CountInHandAtOrAboveLevel(effect->player, 5) != 0) {
            return 1;
        }
    }
    return Ov002_AiCompareBoards(effect->player) < 0;
}
