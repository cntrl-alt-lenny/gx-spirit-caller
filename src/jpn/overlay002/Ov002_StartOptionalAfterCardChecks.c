#include "../game/ov002_effect_steps.h"
#include "../game/ov002_activation.h"
#include "../game/ov002_activation_summon.h"
#include "../game/ov002_field_counts.h"
#include "../game/ov002_start_effect.h"
#include "../game/ov002_summon_materials.h"
#include "../game/ov002_summon_rules.h"

int Ov002_StartOptionalAfterCardChecks(Ov002Effect *effect, Ov002Effect *previous) {
    switch (effect->id) {
    case ARCHFIEND_OF_GILFER:
        if (Ov002_CountFreeSpellZones(effect->player) == 0) {
            return -1;
        }
        if (Ov002_CountFittingSlots(effect) == 0) {
            return -1;
        }
        break;
    case 0x1445:
        if (DUEL.players[effect->player & 1].deckCount == 0) {
            return -1;
        }
        break;
    case WATAPON:
    case 0x197d:
        if (Ov002_CanSummonSourceFromHand(effect, previous) == 0) {
            return -1;
        }
        break;
    case 0x190a:
        if (Ov002_CanActivateSummonWithSameIdInHand(effect, previous) == 0) {
            return -1;
        }
        break;
    case WATER_DRAGON:
        if (Ov002_CanReviveWaterDragonMaterials(effect, previous) == 0) {
            return -1;
        }
        break;
    case ARMED_CHANGER:
        if (Ov002_CanActivateWithListableCard(effect, previous) == 0) {
            return -1;
        }
        break;
    case 0x1a28:
        if (Ov002_CanTributeAllOrUseCopyEffect(effect, previous) == 0) {
            return -1;
        }
        break;
    }
    return Ov002_StartOptionalActivation(effect, previous);
}
