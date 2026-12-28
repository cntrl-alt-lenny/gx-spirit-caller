#include "game/ov002_command_ids.h"
#include "../game/ov002_field.h"

extern void Ov002_UnlinkViserDesOnControlChange(int from, int to);
extern void Ov002_QueueCommand(u16 command, u16 a, u16 b, u16 c);
extern void Ov002_TriggerControlChangeEffects(int from, int to);

/* first and second hold a player in the low byte and a slot in the high one. Both need a card. */
void Ov002_QueueSwapSlots(int player, u16 first, u16 second) {
    u8 firstPlayer = first;
    int firstSlot = (first >> 8) & 0xff;
    u8 secondPlayer = second;
    int secondSlot = (second >> 8) & 0xff;
    u16 secondId = SLOT(secondPlayer, secondSlot).card.id;
    u16 firstId = SLOT(firstPlayer, firstSlot).card.id;

    if (firstId == 0 || secondId == 0) {
        return;
    }
    Ov002_UnlinkViserDesOnControlChange(first, second);
    Ov002_UnlinkViserDesOnControlChange(second, first);
    Ov002_QueueCommand((u16)((player ? DUEL_CMD_PLAYER_BIT : 0) | DUEL_CMD_SWAP_SLOTS), first,
            second, 0);
    Ov002_TriggerControlChangeEffects(first, second);
    Ov002_TriggerControlChangeEffects(second, first);
}
