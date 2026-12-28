#include "../game/ov002_effect_steps.h"

extern void Ov002_QueueCommand(u16 command, u16 a, u16 b, u16 c);

/* Unless the targeted monster is immune, marks its attack as used and ends the Battle
 * Phase. */
int Ov002_ResolveNegateAttack(Ov002Effect *effect) {
    int target;
    int player, slot;

    if (Ov002_IsTargetStillThere(effect, 0, 0)) {
        target = Ov002_GetTargetSlot(effect, 0);
        player = (u8)target;
        slot = (u8)(((u16)target) >> 8);
        if (!Ov002_IsSlotUnaffectedByEffect(effect, player, slot)) {
            Ov002_QueueCommand((u16)((player != 0 ? DUEL_CMD_PLAYER_BIT : 0) |
                    DUEL_CMD_SET_ATTACK_USED), (u16)slot, 1, 0);
            Ov002_QueueCommand((u16)((effect->player != 0 ? DUEL_CMD_PLAYER_BIT : 0) |
                    DUEL_CMD_END_BATTLE_PHASE), 0, 0, 0);
        }
    }
    return 0;
}
