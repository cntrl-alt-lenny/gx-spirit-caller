#include "../game/ov002_fusion_effect.h"

extern int Ov002_CanActivateFusionFromList(Ov002Effect *effect, Ov002Effect *previous);
extern int Ov002_ResolveFusionSummon(Ov002Effect *effect, Ov002Effect *previous);

/* Chooses the Fusion Monster, then goes on in Ov002_ResolveFusionSummon at step 0x63 with no
 * materials. */
int Ov002_ResolveInstantFusion(Ov002Effect *effect, Ov002Effect *previous) {
    unsigned player = effect->player ^ effect->swapPlayer;

    switch (FUSION.step) {
    case RESOLVE_BEGIN:
        if (Ov002_CanActivateFusionFromList(effect, previous) == 0) {
            return 0;
        }
        Ov002_ShowPrompt(effect->player, MSG_CHOOSE_FUSION);
        return 0x7f;
    case 0x7f:
        Ov002_OpenCardList(player, LIST_CHOOSE_ONE, effect->id, 0);
        return 0x7e;
    case 0x7e:
        FUSION.fusionId = Ov002_GetChosenListCard()->id;
        {
            Ov002CardWord *card = Ov002_GetChosenListCard();

            FUSION.fusionCopy = Ov002_GetChosenListCard()->index * 2 + card->player;
        }
        FUSION.required = 0;
        FUSION.blockSubstitutes = 0;
        FUSION.index = 0;
        FUSION.materialCodes[0] = 0;
        return 0x63;
    default:
        return Ov002_ResolveFusionSummon(effect, previous);
    }
}
