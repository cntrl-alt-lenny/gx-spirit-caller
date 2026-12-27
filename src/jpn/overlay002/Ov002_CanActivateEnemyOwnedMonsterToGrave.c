#include "../game/ov002_effect_steps.h"
#include "../game/ov002_battle.h"

extern void *Ov002_GetCardWordByCopy(unsigned int copy);
extern int Card_IsMonster(unsigned int id);

int Ov002_CanActivateEnemyOwnedMonsterToGrave(Ov002Effect *effect) {
    DestructionEvent *details = (DestructionEvent *)&effect->value;

    Ov002CardWord *card;

    if (effect->event == EVENT_DESTROYED) {
        card = Ov002_GetCardWordByCopy(details->copy);
        if (card == 0) {
            return 0;
        }
        if (details->controller == effect->player) {
            return 0;
        }
        if (card->player != 1 - effect->player) {
            return 0;
        }
        if (details->destination != GRAVE) {
            return 0;
        }
        return Card_IsMonster(card->id) != 0;
    }
    return 0;
}
