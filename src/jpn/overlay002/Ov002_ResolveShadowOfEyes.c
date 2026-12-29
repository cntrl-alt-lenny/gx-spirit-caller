#include "../game/ov002_player_fields.h"
#include "../game/ov002_effect_steps.h"
#include "../game/ov002_battle.h"
#include "../game/ov002_summon.h"

/* Turns a face-down card in defence position face up in attack position. */
int Ov002_ResolveShadowOfEyes(Ov002Effect *effect) {
    int target;
    int player, slot;
    int row;

    if (effect->effectNegated) {
        return 0;
    }

    if (Ov002_IsTargetStillThere(effect, 0, 0) != 0) {
        target = Ov002_GetTargetSlot(effect, 0);
        player = target & 0xff;
        slot = ((u16)target >> 8) & 0xff;

        row = PLAYER_OFFSET(player);

        /* Keep the byte offset for battlePosition to match the indexed load. */
        if (*(u16 *)((char *)gOv002_Duel_BattlePosition + row + SLOT_OFFSET(slot)) == 0) {
            return 0;
        }
        if (ACTIVE(row, slot) != 0) {
            return 0;
        }

        Ov002_TryChangePosition(effect, player, slot, 1, 2);
    }
    return 0;
}
