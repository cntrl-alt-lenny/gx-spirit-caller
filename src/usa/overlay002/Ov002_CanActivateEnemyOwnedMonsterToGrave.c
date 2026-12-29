#include "../game/ov002_effect_steps.h"
#include "../game/ov002_battle.h"
#include "../game/card_text.h"
#include "../game/ov002_activation.h"

int Ov002_CanActivateEnemyOwnedMonsterToGrave(Ov002Effect *effect) {
    SlotDepartureEvent *details = &effect->departure;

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
