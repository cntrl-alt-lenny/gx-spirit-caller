#include "../game/ov002_effect_steps.h"
#include "../game/ov002_activation_summon.h"
#include "../game/ov002_card_search.h"
#include "../game/ov002_choose_targets.h"

int Ov002_ChooseGraveRecoveryWithPolymerization(Ov002Effect *effect, Ov002Effect *previous) {
    int state = EFFECTS.choiceState;

    switch (state) {
    case 0:
        if (Ov002_CanActivateRecoverFusionMaterial(effect, previous) == 0) {
            return 1;
        }
    case 1:
        return Ov002_ChooseListTarget(effect, previous);
    case 2: {
        int player = effect->player;
        int result = Ov002_FindLastInGraveByName(player, POLYMERIZATION);
        if (result < 0) {
            break;
        }
        {
            int gravePlayer = effect->player;
            Ov002CardWord *rec = &DUEL.players[gravePlayer & 1].grave[result];
            Ov002_AddListTarget(effect, gravePlayer, GRAVE, COPY_AT(rec));
        }
        {
            Ov002CardWord *chosen = Ov002_GetChosenListCard();
            int area = Ov002_GetChosenListArea();
            Ov002CardWord *ownerCard = Ov002_GetChosenListCard();
            Ov002CardWord *indexCard = Ov002_GetChosenListCard();
            Ov002_AddListTarget(effect, chosen->player, area, indexCard->index * 2 + ownerCard->player);
        }
    }
        break;
    default:
        break;
    }
    return 1;
}
