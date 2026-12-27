#include "game/ov002_command_ids.h"

#include "../game/ov002_duel.h"

extern void Ov002_UnlinkViserDesOnControlChange(int arg0, int arg1);
extern void Ov002_QueueCommand(
        unsigned short command, unsigned short a1, unsigned short a2, unsigned short a3);
extern void Ov002_TriggerControlChangeEffects(int arg0, int arg1);

void Ov002_QueueMoveSlot(unsigned short source, unsigned short destination) {
    int a = source & 0xff;
    int b = (source >> 8) & 0xff;
    int c = destination & 0xff;
    int d = (destination >> 8) & 0xff;
    if (data_ov002_022cf08c.players[a & 1].slots[b].card.id == 0) {
        return;
    }
    if (data_ov002_022cf08c.players[c & 1].slots[d].card.id != 0) {
        return;
    }
    Ov002_UnlinkViserDesOnControlChange(source, destination);
    Ov002_QueueCommand((unsigned short)((a ? DUEL_CMD_PLAYER_BIT : 0) | DUEL_CMD_MOVE_SLOT), source,
            destination, 0);
    Ov002_TriggerControlChangeEffects(source, destination);
}
