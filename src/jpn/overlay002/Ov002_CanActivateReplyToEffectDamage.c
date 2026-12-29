#include "../game/ov002_duel.h"
#include "../game/ov002_effect_steps.h"
#include "../game/card_text.h"
#include "../game/ov002_costs.h"

extern unsigned int Card_GetIcon(int id);

int Ov002_CanActivateReplyToEffectDamage(Ov002Effect *effect, Ov002Effect *previous) {
    if (previous == 0) {
        return 0;
    }
    if (Card_IsMonster(previous->id) == 0) {
        if (previous->category != 0) {
            return 0;
        }
        if (Card_GetIcon(previous->id) == 4) {
            return 0;
        }
    }
    if (effect->id == TRAP_OF_BOARD_ERASER) {
        if ((int)gOv002_Duel.players[(1 - effect->player) & 1].handCount == 0) {
            return 0;
        }
    }
    if (previous->player == effect->player) {
        return (Ov002_GetEffectDamageSides(previous) & 1) > 0;
    } else {
        return (Ov002_GetEffectDamageSides(previous) & 2) > 0;
    }
}
