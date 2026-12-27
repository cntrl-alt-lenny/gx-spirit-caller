#include "../game/ov002_effect_steps.h"

extern int Card_IsMonster(int id);
extern unsigned int Card_GetIcon(int id);
extern int Ov002_GetEffectDamageSides(Ov002Effect *self);
extern char data_ov002_022cf0a4[];

int Ov002_CanActivateDamageReplyWithDeckCheck(Ov002Effect *effect, Ov002Effect *previous) {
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
    switch (effect->id) {
    case DAMAGE_POLYLIZER:
        if (*(int *)(((char *)&DUEL) + 0x10) == 0) {
            return 0;
        }
        if (*(int *)(((char *)&DUEL) + 0x878) == 0) {
            return 0;
        }
        break;
    case FUSION_GUARD:
        if (*(int *)(data_ov002_022cf0a4 + (effect->player & 1) * (int)sizeof(Ov002Player)) == 0) {
            return 0;
        }
        break;
    }
    return Ov002_GetEffectDamageSides(previous) > 0;
}
