#include "game/ov002_command_ids.h"

typedef unsigned short u16;

extern int Ov002_SlotHasEffect(int player, int slot, int effectId);
extern void Ov002_QueueCommand(u16 command, u16 b, u16 c, u16 d);

void Ov002_QueueRemoveSlotEffect(int player, int slot, int effect, int all) {
    int playerBit;
    if (Ov002_SlotHasEffect(player, slot, effect) == 0) {
        return;
    }
    playerBit = (player != 0) ? DUEL_CMD_PLAYER_BIT : 0;
    Ov002_QueueCommand((u16)(playerBit | DUEL_CMD_REMOVE_SLOT_EFFECT), (u16)((slot & 0xFF) | 0x100),
            (u16)effect, (u16)all);
}
