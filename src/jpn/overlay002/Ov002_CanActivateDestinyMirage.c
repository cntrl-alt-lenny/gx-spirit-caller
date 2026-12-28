#include "../game/ov002_effect_steps.h"

extern int Card_IsDestinyHero(int id);
extern int Ov002_CountFreeMonsterZones(int player);
extern int Ov002_CanSpecialSummon(int player);

int Ov002_CanActivateDestinyMirage(Ov002Effect *effect) {
    SlotDepartureEvent *details = &effect->departure;

    if (effect->event == EVENT_SLOT_DEPARTURE && details->controller == effect->player &&
            details->slot <= LAST_MONSTER_SLOT && details->sourcePlayer != effect->player &&
            !details->battleLoss && details->countsAsDestroyed && details->destination == GRAVE &&
            Card_IsDestinyHero(DUEL.records[details->copy].id)) {
        if (Ov002_CountListableCards(effect->player, effect->id, 0) == 0) {
            return 0;
        }
        if (Ov002_CountFreeMonsterZones(effect->player) == 0) {
            return 0;
        }
        return Ov002_CanSpecialSummon(effect->player) != 0;
    }
    return 0;
}
