#include "../game/ov002_battle.h"
#include "../game/ov002_summon.h"

extern char gOv002_Duel_BattlePosition[];

int Ov002_ResolveBlockAttack(Ov002Effect *effect) {
    int location;

    if (effect->effectNegated) {
        return 0;
    }

    if (Ov002_IsTargetStillThere(effect, 0, &location)) {
        int player = location & 0xff;
        int side = player & 1;
        int slot = ((int)(unsigned short)location >> 8) & 0xff;
        unsigned short position = gOv002_Duel.players[side].slots[slot].battlePosition;
        if (position == 0) {
            Ov002_TryChangePosition(effect, player, slot, 0, 0);
        }
    }
    return 0;
}
