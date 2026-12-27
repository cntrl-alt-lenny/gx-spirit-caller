#include "../game/ov002_effect_steps.h"

extern int Ov002_CanTribute(int self, int player, int slot);
extern int Ov002_CountFreeMonsterZonesFor(int unused_a, int);
extern int Ov002_IsZoneUsable(int side, int slot);
extern int Ov002_CanSpecialSummon(int);
extern char data_ov002_022cf098[];

int Ov002_CanActivateTributeSelfForHandSummon(Ov002Effect *effect) {
    unsigned int i;

    if (!Ov002_CanTribute(effect->player, effect->player, effect->slot)) {
        return 0;
    }
    if (!Ov002_CountFreeMonsterZonesFor((int)effect, effect->player)) {
        if (!Ov002_IsZoneUsable(effect->player, effect->slot)) {
            return 0;
        }
    }
    if (!Ov002_CanSpecialSummon(effect->player)) {
        return 0;
    }
    i = 0;
    if (*(unsigned int *)(data_ov002_022cf098 + (effect->player & 1) *
            (int)sizeof(Ov002Player)) > i) {
        do {
            if (Ov002_CountListableCards(effect->player, effect->id, i)) {
                return 1;
            }
            i++;
        } while (i < *(unsigned int *)(((char *)&DUEL) + (effect->player & 1) *
                (int)sizeof(Ov002Player) + 0xc));
    }
    return 0;
}
