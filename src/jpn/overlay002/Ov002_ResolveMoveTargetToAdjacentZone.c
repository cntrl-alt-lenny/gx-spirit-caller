#include "../game/ov002_effect_steps.h"

extern int Ov002_EffectStillFitsSlot(Ov002Effect *effect, int player, int slot);
extern int Ov002_IsZoneFreeIncludingBattle(int player, int slot);
extern void Ov002_QueueCommand(u16 command, u16 a, u16 b, u16 c);

/* Moves the targeted card to the zone in the high byte of targets[1], on the same side. */
int Ov002_ResolveMoveTargetToAdjacentZone(Ov002Effect *effect) {
    int target, player, slot, zone;

    if (Ov002_IsTargetStillThere(effect, 0, 0) == 0) {
        goto end;
    }
    target = Ov002_GetTargetSlot(effect, 0);
    player = target & 0xff;
    slot = ((u16)target >> 8) & 0xff;
    if (Ov002_EffectStillFitsSlot(effect, player, slot) == 0) {
        goto end;
    }
    zone = (effect->targets[1] >> 8) & 0xff;
    if (Ov002_IsZoneFreeIncludingBattle(effect->player, zone) == 0) {
        goto end;
    }
    Ov002_QueueCommand((u16)((effect->player ? DUEL_CMD_PLAYER_BIT : 0) | DUEL_CMD_MOVE_SLOT),
            (u16)((u8)player | ((u8)slot << 8)), (u16)((u8)player | ((u8)zone << 8)), 0);
end:
    return 0;
}
