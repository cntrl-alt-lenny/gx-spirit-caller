#include "../game/ov002_effect_steps.h"

extern int Ov002_CountFaceUpMonstersWhere(int player, int (*test)(int cardId));
extern int Card_IsDestinyHero(int id);
extern int Ov002_CanActivateSummonFromHandList(Ov002Effect *effect, Ov002Effect *context);

int Ov002_CanActivateDSpirit(Ov002Effect *effect, Ov002Effect *previous) {
    if (effect->event != EVENT_USE_SPELL_TRAP_TABLE) {
        if (Ov002_CountFaceUpMonstersWhere(effect->player, Card_IsDestinyHero) != 0) {
            return 0;
        }
    }
    return Ov002_CanActivateSummonFromHandList(effect, previous);
}
