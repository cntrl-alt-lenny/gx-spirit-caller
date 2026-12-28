#include "game/ov002_command_ids.h"
#include "../game/ov002_field.h"

extern void Ov002_UnlinkViserDesOnControlChange(int from, int to);
extern void Ov002_QueueCommand(u16 command, u16 a, u16 b, u16 c);
extern void Ov002_TriggerControlChangeEffects(int from, int to);

/* Moves a card to an empty slot. Both places have the player in the low byte and the slot in the
 * high byte. */
void Ov002_QueueMoveSlot(u16 source, u16 destination) {
    int sourcePlayer = source & 0xff;
    int sourceSlot = (source >> 8) & 0xff;
    int targetPlayer = destination & 0xff;
    int targetSlot = (destination >> 8) & 0xff;

    if (SLOT(sourcePlayer, sourceSlot).card.id == 0) {
        return;
    }
    if (SLOT(targetPlayer, targetSlot).card.id != 0) {
        return;
    }
    Ov002_UnlinkViserDesOnControlChange(source, destination);
    Ov002_QueueCommand((u16)((sourcePlayer ? DUEL_CMD_PLAYER_BIT : 0) | DUEL_CMD_MOVE_SLOT), source,
            destination, 0);
    Ov002_TriggerControlChangeEffects(source, destination);
}
