#include "../game/ov002_ai.h"
#include "game/ov002_decision_cards.h"

extern int Ov002_AiHasDiscardCandidate(int player);
extern int Ov002_CountInGraveByType(int player, int type);
extern int Ov002_AiHasCardInHandOrField(int player, int cardId);
extern int Ov002_CountInGrave(int side, unsigned int id);
extern int Ov002_CountMonstersInHand(int player);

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
        if (Ov002_CountInGrave(player, CYBER_DRAGON) != 0) {
            return 1;
        }
    }
    player = effect->player;
    return Ov002_CountMonstersInHand(player) == 0;
}
