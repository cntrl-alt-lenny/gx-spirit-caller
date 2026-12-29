#include "../game/ov002_duel.h"
#include "../game/ov002_events.h"
#include "../game/ov002_piles.h"

#include "../game/ov002_effect.h"

int Ov002_ResolveSimultaneousLoss(struct Ov002Effect *effect) {
    int i;
    Ov002_BeginEventGroup();
    for (i = 0; i < 2; i++) {
        int player = gOv002_Duel.turnPlayer ^ i;
        int match = (player == effect->player) ? 0 : 1;
        Ov002_SendDeckTopToGrave(player, 1, match);
    }
    Ov002_EndEventGroup();
    return 0;
}
