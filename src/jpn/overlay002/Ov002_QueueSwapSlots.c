#include "game/ov002_command_ids.h"

#include "../game/ov002_duel.h"

extern void Ov002_UnlinkViserDesOnControlChange(int arg0, int arg1);
extern void Ov002_QueueCommand(unsigned short command, unsigned short a1, unsigned short a2,
        unsigned short a3);
extern void Ov002_TriggerControlChangeEffects(int arg0, int arg1);
void Ov002_QueueSwapSlots(int flag, unsigned short arg1, unsigned short arg2) {
    unsigned char a = arg1;
    int b = (arg1 >> 8) & 0xff;
    unsigned char c = arg2;
    int d = (arg2 >> 8) & 0xff;
    unsigned short id2 = data_ov002_022cf08c.players[c & 1].slots[d].card.id;
    unsigned short id1 = data_ov002_022cf08c.players[a & 1].slots[b].card.id;
    if (id1 == 0 || id2 == 0) return;
    Ov002_UnlinkViserDesOnControlChange(arg1, arg2);
    Ov002_UnlinkViserDesOnControlChange(arg2, arg1);
    Ov002_QueueCommand((unsigned short)((flag ? DUEL_CMD_PLAYER_BIT : 0) | DUEL_CMD_SWAP_SLOTS),
            arg1, arg2, 0);
    Ov002_TriggerControlChangeEffects(arg1, arg2);
    Ov002_TriggerControlChangeEffects(arg2, arg1);
}
