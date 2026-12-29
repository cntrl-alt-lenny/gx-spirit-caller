#include "../game/ov002_effect_steps.h"
#include "../game/ov002_activation_summon.h"
#include "../game/ov002_field_counts.h"

int Ov002_CanActivateSummonWithNamedAlly(Ov002Effect *effect, Ov002Effect *context) {
    int requiredId;

    if (Ov002_CanActivateSpecialSummonWithFreeZone(effect, context) == 0) {
        return 0;
    }
    if (effect->event != EVENT_USE_SPELL_TRAP_TABLE) {
        switch (effect->id) {
        case 0x15b6:
            requiredId = 0x157f;
            break;
        case SAGES_STONE:
            requiredId = DARK_MAGICIAN_GIRL;
            break;
        case MUSTERING_OF_THE_DARK_SCORPIONS:
            requiredId = DON_ZALOOG;
            break;
        }
        if (Ov002_CountFaceUpCardsOf(effect->player, requiredId) == 0) {
            return 0;
        }
    }
    return 1;
}
