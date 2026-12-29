#include "../game/ov002_duel.h"
#include "../game/ov002_effect.h"
#include "../game/ov002_piles.h"

int Ov002_StartRemoveThreeFromDeckTop(Ov002Effect *p) {
    int idx = p->player & 1;
    if (gOv002_Duel.players[idx].deckCount >= 3) {
        Ov002_RemoveDeckTopFromPlay(p->player, 3, 0);
        p->targets[2] = 1;
    }
    return 1;
}
