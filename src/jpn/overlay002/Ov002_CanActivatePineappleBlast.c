#include "../game/ov002_effect_steps.h"
#include "../game/ov002_summon.h"
#include "../game/ov002_field_counts.h"

/* The other player must have more monsters, and the event must be a Normal Summon by this effect's
 * player. */
int Ov002_CanActivatePineappleBlast(Ov002Effect *effect) {
    int opposingCount = Ov002_CountMonsters(1 - effect->player);
    int ownCount = Ov002_CountMonsters(effect->player);

    if (opposingCount <= ownCount) {
        return 0;
    }
    if (effect->event == EVENT_NORMAL_SUMMON) {
        Ov002SummonEvent *summon = &effect->detail.summon;

        return summon->player == effect->player;
    }
    return 0;
}
