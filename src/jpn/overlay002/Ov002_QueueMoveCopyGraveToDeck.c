#include "game/ov002_areas.h"
#include "game/ov002_command_ids.h"

#include "../game/ov002_duel.h"

extern int Ov002_FindInGrave(int player, int copy);
extern int Card_IsFusion(int id);
extern void Ov002_QueueCommand(u16 command, u16 a, u16 b, u16 c);
extern void Ov002_RecordEvent(int event, u32 details);

/* Moves a card of the grave to the deck, or Fusion Deck. A zero `flag` sets bit 6 of the
 * command's destination. Returns 0 if the card is not in the grave. */
int Ov002_QueueMoveCopyGraveToDeck(int player, int copy, int flag) {
    int area;
    if (Ov002_FindInGrave(player, copy) >= 0) {
        area = Card_IsFusion(gOv002_Duel.records[copy].id) ? EXTRA_DECK : DECK;
        Ov002_QueueCommand(DUEL_CMD_MOVE_COPY,
                ((copy & 0x3ff) << 6) | ((player & 1) | (GRAVE << 1)),
                (player & 1) | ((area & 0x1f) << 1) | ((flag == 0) << 6), 0);
        Ov002_RecordEvent(0x24, 0);
        return 1;
    }
    return 0;
}
