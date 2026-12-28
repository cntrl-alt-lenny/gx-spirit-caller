#include "../game/ov002_effect_steps.h"
#include "../game/ov002_battle.h"

extern char gOv002_Duel_BattlePosition[];
extern int Ov002_TryChangePosition(Ov002Effect *effect, int player, int slot, int toggleFace,
        int minFlipKind);

/* Turns a monster in defence position to attack position, face up if it was face down. */
int Ov002_ResolveStopDefense(Ov002Effect *effect) {
    int target;

    if (effect->effectNegated) {
        return 0;
    }
    if (Ov002_IsTargetStillThere(effect, 0, &target) != 0) {
        int player = target & 0xff;
        int slot = ((u16)target >> 8) & 0xff;
        int row = PLAYER_OFFSET(player);
        int offset = SLOT_OFFSET(slot);

        if (*(u16 *)(gOv002_Duel_BattlePosition + row + offset) != 0) {
            if (*(u16 *)(gOv002_Duel_SlotActive + row + offset) != 0) {
                Ov002_TryChangePosition(effect, player, slot, 0, 1);
            } else {
                Ov002_TryChangePosition(effect, player, slot, 1, 1);
            }
        }
    }
    return 0;
}
