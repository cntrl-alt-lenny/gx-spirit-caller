#include "game/ov002_command_ids.h"
#include "../game/ov002_events.h"
#include "../game/ov002_leave_field.h"
#include "../game/ov002_queue.h"
#include "../game/ov002_queue_moves.h"

#include "../game/ov002_duel.h"
#include "game/ov002_areas.h"

extern int Card_IsFusion(int id);

void Ov002_QueueRemoveFromPlayOrSendToGrave(int player, int copy, int opposingEffect) {
    int id = gOv002_Duel.records[copy].id;

    if (Ov002_GoesToGrave(copy) == 0) {
        int area = (Card_IsFusion(id) != 0) ? EXTRA_DECK : DECK;
        int opposing = (opposingEffect != 0) ? 1 : 0;
        int packed = (player != 0) ? DUEL_CMD_PLAYER_BIT : 0;
        packed |= DUEL_CMD_REMOVE_FROM_PLAY;
        Ov002_QueueCommand((unsigned short)packed, (unsigned short)area,
                (unsigned short)opposing, (unsigned short)copy);
        Ov002_RecordEvent(0x24, 0);
    } else {
        Ov002_QueueMoveCopyDeckToGrave(player, copy, opposingEffect);
    }
}
