#include "../game/ov002_effect_steps.h"

extern int Ov002_CountFreeSpellZones(int);
extern int Ov002_StartOptionalActivation(Ov002Effect *effect, void *previous);
extern int Ov002_CanActivateWithListableCard(void *effect, void *);
extern int Ov002_CanActivateSummonWithSameIdInHand(void *self, int);
extern int Ov002_CanReviveWaterDragonMaterials(Ov002Effect *self, void *);
extern int Ov002_CanSummonSourceFromHand(void *self, int);
/* This caller forwards its second argument. The callee reads only the first. */
extern int Ov002_CanTributeAllOrUseCopyEffect(void *self, void *);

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
        if (Ov002_CanSummonSourceFromHand(effect, (int)previous) == 0) {
            return -1;
        }
        break;
    case 0x190a:
        if (Ov002_CanActivateSummonWithSameIdInHand(effect, (int)previous) == 0) {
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
