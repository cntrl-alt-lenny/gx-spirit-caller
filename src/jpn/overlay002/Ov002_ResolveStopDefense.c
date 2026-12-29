#include "../game/ov002_duel.h"
#include "../game/ov002_effect_steps.h"
#include "../game/ov002_battle.h"
#include "../game/ov002_summon.h"

extern char gOv002_Duel_BattlePosition[];

/* Turns a monster in defence position to attack position, face up if it was face down. */
int Ov002_ResolveStopDefense(Ov002Effect *effect) {
    int target;

    if (effect->effectNegated) {
        return 0;
    }
    if (Ov002_IsTargetStillThere(effect, 0, &target) != 0) {
        int player = target & 0xff;
        int slot = ((u16)target >> 8) & 0xff;

        if (gOv002_Duel.players[player & 1].slots[slot].battlePosition != 0) {
            if (gOv002_Duel.players[player & 1].slots[slot].faceUp != 0) {
                Ov002_TryChangePosition(effect, player, slot, 0, 1);
            } else {
                Ov002_TryChangePosition(effect, player, slot, 1, 1);
            }
        }
    }
    return 0;
}
