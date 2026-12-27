#include "game/ov002_command_ids.h"

#include "ov002_core.h"
extern int Ov002_IsTargetStillThere(void *self, int idx, int out);
extern int Ov002_EffectStillFitsSlot(void *effect, int player, int slot);
extern int Ov002_IsZoneFreeIncludingBattle(int side, int idx);

/* The move keeps the player byte from the original target. */
int Ov002_ResolveMoveTargetToAdjacentZone(struct Ov002Self *arg0) {
    int ret, b0, b1, c;
    if (Ov002_IsTargetStillThere(arg0, 0, 0) == 0) goto end;
    ret = Ov002_GetTargetSlot((struct node *)arg0, 0);
    b0 = ret & 0xff;
    b1 = ((u16)ret >> 8) & 0xff;
    if (Ov002_EffectStillFitsSlot(arg0, b0, b1) == 0) goto end;
    c = (*(u16 *)((char *)arg0 + 10) >> 8) & 0xff;
    if (Ov002_IsZoneFreeIncludingBattle(arg0->b0, c) == 0) goto end;
    Ov002_QueueCommand((u16)((arg0->b0 ? DUEL_CMD_PLAYER_BIT : 0) | DUEL_CMD_MOVE_SLOT),
                        (u16)((u8)b0 | ((u8)b1 << 8)),
                        (u16)((u8)b0 | ((u8)c << 8)), 0);
end:
    return 0;
}
