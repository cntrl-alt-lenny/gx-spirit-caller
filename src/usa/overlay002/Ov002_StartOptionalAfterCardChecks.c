#include "../game/ov002_effect_steps.h"

extern int Ov002_CountFreeSpellZones(int player);
extern int Ov002_StartOptionalActivation(Ov002Effect *effect, Ov002Effect *previous);
extern int Ov002_CanActivateWithListableCard(Ov002Effect *effect, Ov002Effect *previous);
extern int Ov002_CanActivateSummonWithSameIdInHand(Ov002Effect *self, Ov002Effect *arg);
extern int Ov002_CanReviveWaterDragonMaterials(Ov002Effect *self, Ov002Effect *unused1);
extern int Ov002_CanSummonSourceFromHand(Ov002Effect *effect, Ov002Effect *context);
/* This caller forwards its second argument. The callee reads only the first. */
extern int Ov002_CanTributeAllOrUseCopyEffect(Ov002Effect *self, Ov002Effect *unusedPrevious);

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
