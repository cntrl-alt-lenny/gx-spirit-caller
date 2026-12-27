#include "../game/ov002_effect_steps.h"

extern int Card_IsMonster(int id);
extern unsigned int Card_GetIcon(int id);
extern int Ov002_GetEffectDamageSides(Ov002Effect *self);
extern char data_ov002_022cf098[];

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
        if (*(int *)(data_ov002_022cf098 + ((1 - effect->player) & 1) * 0x868) == 0) {
            return 0;
        }
    }
    if (previous->player == effect->player) {
        return (Ov002_GetEffectDamageSides(previous) & 1) > 0;
    } else {
        return (Ov002_GetEffectDamageSides(previous) & 2) > 0;
    }
}
