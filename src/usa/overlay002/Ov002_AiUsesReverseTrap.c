#include "../game/ov002_ai.h"

extern int Ov002_AiCompareBoards(int player);

int Ov002_AiUsesReverseTrap(Ov002Effect *effect) {
    int score;
    int useCard;

    if (effect->slot >= FIELD_SLOT) {
        return 0;
    }
    if (Ov002_AiCompareBoards(effect->player) > 0) {
        return 0;
    }
    DUEL.players[effect->player & 1].slots[effect->slot].faceUp = 1;
    score = Ov002_AiCompareBoards(effect->player);
    DUEL.players[effect->player & 1].slots[effect->slot].faceUp = 0;
    useCard = 0;
    if (score > 0) {
        useCard = 1;
    }
    return useCard;
}
