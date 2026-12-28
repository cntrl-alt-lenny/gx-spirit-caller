#include "../game/ov002_duel.h"
#include "../game/ov002_effect_steps.h"

extern Ov002CardWord *Ov002_GetListCard(int index);
#define LIST_CARD(index) (*Ov002_GetListCard(index))

/* Target the first two listed Hydrogeddon and the first listed Oxygeddon in the grave. */
int Ov002_ChooseWaterDragon(Ov002Effect *effect, Ov002Effect *context) {
    int i;

    if (Ov002_CanActivateEffect(effect, context) == 0) {
        return -1;
    }
    Ov002_ListCards(effect->player, effect->id, HYDROGEDDON);
    for (i = 0; i < 2; i++) {
        Ov002_AddListTarget(effect, effect->player, GRAVE, COPY(LIST_CARD(i)));
    }
    Ov002_ListCards(effect->player, effect->id, OXYGEDDON);
    Ov002_AddListTarget(effect, effect->player, GRAVE, COPY(LIST_CARD(0)));
    return 1;
}
