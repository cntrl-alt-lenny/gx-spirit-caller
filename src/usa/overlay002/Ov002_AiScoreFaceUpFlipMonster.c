#include "../game/ov002_ai.h"
#include "../game/ov002_ai_targets.h"

extern int Card_GetFlipKind(int id);

/* An Ov002AiScore: 1 for a face-up monster with either flip kind, else 0. */
int Ov002_AiScoreFaceUpFlipMonster(int player, int slot) {
    int score = 0;

    if (Card_GetFlipKind(DUEL.players[player & 1].slots[slot].card.id) != 0) {
        if (DUEL.players[player & 1].slots[slot].faceUp != 0) {
            score = 1;
        }
    }
    return score;
}
