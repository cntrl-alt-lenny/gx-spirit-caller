#include "../game/ov002_effect_steps.h"
#include "../game/ov002_activation_summon.h"
#include "../game/ov002_field_counts.h"

extern int Card_IsDestinyHero(int id);

int Ov002_CanActivateDSpirit(Ov002Effect *effect, Ov002Effect *previous) {
    if (effect->event != EVENT_USE_SPELL_TRAP_TABLE) {
        if (Ov002_CountFaceUpMonstersWhere(effect->player, Card_IsDestinyHero) != 0) {
            return 0;
        }
    }
    return Ov002_CanActivateSummonFromHandList(effect, previous);
}
