#include "../game/ov002_ai.h"

extern int Ov002_GetHandCardLevel(int side, int copy);

int Ov002_AiScoreByHandLevel(int player, int handIndex) {
    Ov002CardWord *card = &DUEL.players[player & 1].hand[handIndex];

    return Ov002_GetHandCardLevel(player, COPY_AT(card));
}
