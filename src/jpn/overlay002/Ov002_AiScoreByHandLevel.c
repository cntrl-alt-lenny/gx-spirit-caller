#include "../game/ov002_ai.h"

extern int func_ov002_021c37e4(int side, int copy);

int Ov002_AiScoreByHandLevel(int player, int handIndex) {
    Ov002CardWord *card = &DUEL.players[player & 1].hand[handIndex];

    return func_ov002_021c37e4(player, COPY_AT(card));
}
