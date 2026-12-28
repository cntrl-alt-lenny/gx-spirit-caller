#include "../game/ov002_effect_steps.h"

extern int Ov002_FindLastInGraveById(int player, int cardId);
extern int Ov002_CanActivateRecoverFusionMaterial(Ov002Effect *effect, Ov002Effect *previous);
extern int Ov002_ChooseListTarget(Ov002Effect *effect, Ov002Effect *unusedPrevious);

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
        int result = Ov002_FindLastInGraveById(player, POLYMERIZATION);
        if (result < 0) {
            goto done;
        }
        {
            int bit0b = effect->player;
            Ov002CardWord *rec = &DUEL.players[bit0b & 1].grave[result];
            Ov002_AddListTarget(effect, bit0b, GRAVE, COPY_AT(rec));
        }
        {
            Ov002CardWord *c1 = Ov002_GetChosenListCard();
            int c2 = Ov002_GetChosenListArea();
            Ov002CardWord *c3 = Ov002_GetChosenListCard();
            Ov002CardWord *c4 = Ov002_GetChosenListCard();
            Ov002_AddListTarget(effect, c1->player, c2, c4->index * 2 + c3->player);
        }
    }
        goto done;
    default:
        break;
    }
done:
    return 1;
}
