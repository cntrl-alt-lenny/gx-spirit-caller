#include "game/ov002_command_ids.h"

#include "ov002_core.h"

extern int Ov002_GetSlotCardId(int player, int slot);
extern int func_02030ea4(int id);
extern int Ov002_GetSlotCounterBelowLimit(int player, int idx);

/* Queue an increment or a reset. Only the reset checks the current count here. */
void func_ov002_021d9144(int arg0, int arg1, int arg2) {
    int t = func_02030ea4(Ov002_GetSlotCardId(arg0, arg1));
    if (t == 0)
        return;
    if (arg2 != 0) {
        Ov002_QueueCommand((u16)((arg0 ? DUEL_CMD_PLAYER_BIT : 0) | DUEL_CMD_UPDATE_COUNTER),
                (u16)arg1, 1, 0);
        return;
    }
    {
        int r = Ov002_GetSlotCounterBelowLimit(arg0, arg1);
        if (r == 0)
            return;
    }
    Ov002_QueueCommand((u16)((arg0 ? DUEL_CMD_PLAYER_BIT : 0) | DUEL_CMD_UPDATE_COUNTER), (u16)arg1,
            0, 0);
}
