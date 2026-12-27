#include "game/ov002_command_ids.h"

extern int Ov002_GetSlotLinkKind(int player, int slot, int sourcePlayer, int sourceSlot);
extern void Ov002_QueueCommand(unsigned short command, unsigned short b, unsigned short c,
        unsigned short d);

void Ov002_QueueRemoveSlotEffectByPair(int arg0, int arg1, int arg2, int arg3) {
    unsigned short v = (unsigned short)arg2;
    if (Ov002_GetSlotLinkKind(arg0, arg1, arg2 & 0xff, (v >> 8) & 0xff) == 0) {
        return;
    }
    Ov002_QueueCommand((unsigned short)((arg0 != 0 ? DUEL_CMD_PLAYER_BIT : 0) |
            DUEL_CMD_REMOVE_SLOT_EFFECT),
                        (unsigned short)((arg1 & 0xff) | 0xa00),
                        (unsigned short)arg2, (unsigned short)arg3);
}
