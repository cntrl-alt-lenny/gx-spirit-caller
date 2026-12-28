#include "../game/ov002_field.h"

extern int Ov002_CountFieldCardsIncludingBattle(int player);

int Ov002_CanActivateBubbleCrash(void) {
    int player;

    for (player = 0; player < 2; player++) {
        u32 fieldCount = Ov002_CountFieldCardsIncludingBattle(player);
        u32 total = DUEL.players[player & 1].handCount;
        total += fieldCount;
        if (total >= 6) {
            return 1;
        }
    }
    return 0;
}
