#include "../game/ov002_battle.h"
#include "../game/ov002_summon.h"

int Ov002_FilterTheTrickyDiscard(u32 player, int area, int handIndex) {
    Ov002Selection *choice = &SUMMON;
    if (player == choice->player && area == HAND) {
        Ov002CardWord *hand = DUEL.players[player & 1].hand;
        if (choice->copy != COPY(hand[handIndex])) {
            return PICK_TARGET_MASK;
        }
    }
    return 0;
}
