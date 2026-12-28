#include "../game/ov002_effect_steps.h"
#include "../game/ov002_battle.h"

extern int Card_IsDestinyHero(int id);
extern int Ov002_CountFreeMonsterZones(int arg0);
extern int Ov002_CanSpecialSummon(int a);

/* Answers event 27 for a Destiny Hero that went from one of the player's monster zones to the
 * graveyard, with the opponent as the event's source player. countsAsDestroyed must be set and unk16 clear. */
int Ov002_CanActivateDestinyMirage(Ov002Effect *effect) {
    SlotDepartureEvent *details = &effect->departure;

    if (effect->event == 27 && details->controller == effect->player &&
            details->slot <= LAST_MONSTER_SLOT && details->sourcePlayer !=effect->player &&
            !details->unk16 && details->countsAsDestroyed && details->destination == GRAVE &&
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
