#include "../game/ov002_player_fields.h"
#include "../game/ov002_effect_steps.h"
#include "../game/ov002_battle.h"

extern int Card_IsDestinyHero(int id);

/* An attack on the player's own face-up Destiny Hero in Attack Position. */
int Ov002_CanActivateDShield(Ov002Effect *effect) {
    int player, slot, row;

    if (effect->event == EVENT_ATTACK) {
        player = BATTLE.other;
        slot = BATTLE.otherSlot;
        if (player == effect->player && BATTLE.direct == 0 &&
                Card_IsDestinyHero(Ov002_GetSlotCardId(player, slot)) != 0) {
            row = PLAYER_OFFSET(player);
            /* Keep the byte offset for battlePosition to match the indexed load. */
            if (*(u16 *)((char *)gOv002_Duel_BattlePosition + row + SLOT_OFFSET(slot)) == 0 &&
                    ACTIVE(row, slot) != 0) {
                return 1;
            }
        }
    }
    return 0;
}
