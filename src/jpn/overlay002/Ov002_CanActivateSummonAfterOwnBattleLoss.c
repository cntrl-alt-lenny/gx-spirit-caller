#include "../game/ov002_effect_steps.h"
#include "../game/ov002_battle.h"

extern char data_ov002_022cf09c[];
extern int Ov002_CanSpecialSummon(int);

int Ov002_CanActivateSummonAfterOwnBattleLoss(Ov002Effect *effect) {
    DestructionEvent *details = (DestructionEvent *)&effect->value;

    if (Ov002_CanSpecialSummon(effect->player) == 0) {
        return 0;
    }
    if (*(int *)(data_ov002_022cf09c + (effect->player & 1) * (int)sizeof(Ov002Player)) == 0) {
        if (Ov002_CountListableCards(effect->player, effect->id,
                Ov002_GetCardListArgument(effect)) == 0) {
            return 0;
        }
    }
    if (effect->event == EVENT_DESTROYED && details->controller == effect->player &&
            details->slot <= 4 && details->unk16 &&
            details->destination == GRAVE) {
        return 1;
    }
    return 0;
}
