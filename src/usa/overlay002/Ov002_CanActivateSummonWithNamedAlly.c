#include "../game/ov002_effect_steps.h"

extern int Ov002_CanActivateSpecialSummonWithFreeZone(Ov002Effect *effect, Ov002Effect *unusedContext);
extern int Ov002_CountFaceUpCardsOf(int player, int id);

int Ov002_CanActivateSummonWithNamedAlly(Ov002Effect *effect, Ov002Effect *context) {
    int requiredId;

    if (Ov002_CanActivateSpecialSummonWithFreeZone(effect, context) == 0) {
        return 0;
    }
    if (effect->event != EVENT_USE_SPELL_TRAP_TABLE) {
        unsigned short effectId = effect->id;
        if (effectId == 0x15b6) {
            goto case1;
        }
        if (effectId == SAGES_STONE) {
            goto case2;
        }
        if (effectId == MUSTERING_OF_THE_DARK_SCORPIONS) {
            requiredId = DON_ZALOOG;
        }
        goto cont;
case1:
        requiredId = 0x157f;
        goto cont;
case2:
        requiredId = DARK_MAGICIAN_GIRL;
cont:
        if (Ov002_CountFaceUpCardsOf(effect->player, requiredId) == 0) {
            return 0;
        }
    }
    return 1;
}
