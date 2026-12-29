#include "../game/ov002_ai.h"
#include "game/ov002_decision_cards.h"
#include "../game/ov002_ai_targets.h"
#include "../game/ov002_card_search.h"

int Ov002_AiUsesMonsterReincarnation(Ov002Effect *effect) {
    int player = effect->player;

    if (Ov002_AiHasDiscardCandidate(player) == 0) {
        return 0;
    }
    player = effect->player;
    if (Ov002_CountInGraveByType(player, 0x15) != 0) {
        return 1;
    }
    player = effect->player;
    if (Ov002_AiHasCardInHandOrField(player, CYBER_DRAGON) == 0) {
        player = effect->player;
        if (Ov002_CountInGraveByExactId(player, CYBER_DRAGON) != 0) {
            return 1;
        }
    }
    player = effect->player;
    return Ov002_CountMonstersInHand(player) == 0;
}
