#include "../game/ov002_duel.h"

#include "../game/ov002_effect.h"
int Ov002_CanActivateInspection(struct Ov002Effect *effect) {
    if (gOv002_Duel.phase != 1) {
        return 0;
    }
    {
        int row;
        if (gOv002_Duel.turnPlayer == effect->player) {
            return 0;
        }
        row = (1 - effect->player) & 1;
        return gOv002_Duel.players[row].handCount != 0;
    }
}
