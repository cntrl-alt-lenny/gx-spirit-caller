#include "../game/ov002_player_fields.h"
#include "../game/ov002_effect_steps.h"
#include "../game/ov002_battle.h"

extern int Card_IsDestinyHero(int id);

/* An attack on the player's own face-up Destiny Hero in Attack Position. */
int Ov002_CanActivateDShield(Ov002Effect *effect) {
    int player, slot;

    if (effect->event == EVENT_ATTACK) {
        player = BATTLE.other;
        slot = BATTLE.otherSlot;
        if (player == effect->player && BATTLE.direct == 0 &&
                Card_IsDestinyHero(Ov002_GetSlotCardId(player, slot)) != 0) {
            if (SLOT(player, slot).battlePosition == 0 && SLOT(player, slot).active != 0) {
                return 1;
            }
        }
    }
    return 0;
}
