#include "../game/ov002_effect_steps.h"
#include "../game/ov002_queue.h"

/* Moves the targeted card to the zone in the high byte of targets[1], on the same side. */
int Ov002_ResolveMoveTargetToAdjacentZone(Ov002Effect *effect) {
    int target, player, slot, zone;

    if (Ov002_IsTargetStillThere(effect, 0, 0) != 0) {
        target = Ov002_GetTargetSlot(effect, 0);
        player = target & 0xff;
        slot = ((u16)target >> 8) & 0xff;
        if (Ov002_EffectStillFitsSlot(effect, player, slot) != 0) {
            zone = (effect->targets[1] >> 8) & 0xff;
            if (Ov002_IsZoneFreeIncludingBattle(effect->player, zone) != 0) {
                Ov002_QueueCommand((u16)((effect->player ? DUEL_CMD_PLAYER_BIT : 0) | DUEL_CMD_MOVE_SLOT),
                        (u16)((u8)player | ((u8)slot << 8)), (u16)((u8)player | ((u8)zone << 8)), 0);
            }
        }
    }
    return 0;
}
