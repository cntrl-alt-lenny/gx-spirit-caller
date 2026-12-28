#include "../game/ov002_effect_steps.h"

extern int Ov002_CountFreeMonsterZonesFor(const void *unusedEffect, int player);
extern int Ov002_CanSpecialSummon(int player);
extern int Ov002_IsSummonTypeAndAttributeAllowed(int player, int cardId);

int Ov002_CanActivateSummonSheepOrLambTokens(Ov002Effect *effect) {
    int need = 0;
    int id;

    if (effect->id != SCAPEGOAT) {
        if (effect->id == STRAY_LAMBS) {
            id = LAMB_TOKEN;
            need = 2;
        }
    } else {
        id = SHEEP_TOKEN;
        need = 4;
    }
    if (effect->event != EVENT_USE_SPELL_TRAP_TABLE) {
        if ((SLOT(effect->player, 11).flags >> 16) & 1) {
            return 0;
        }
    }
    if (Ov002_CountFreeMonsterZonesFor(effect, effect->player) < need) {
        return 0;
    }
    if (Ov002_CanSpecialSummon(effect->player) == 0) {
        return 0;
    }
    return Ov002_IsSummonTypeAndAttributeAllowed(effect->player, id) != 0;
}
