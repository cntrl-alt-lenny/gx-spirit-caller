#include "game/ov002_command_ids.h"

#include "../game/ov002_duel.h"
#include "game/ov002_areas.h"

extern void Ov002_QueueCommand(u16 command, u16 a, u16 b, u16 c);

extern int Ov002_GoesToGrave(int copy);

extern int Card_IsFusion(int id);
extern void Ov002_RecordEvent(int event, u32 details);
extern void Ov002_QueueMoveCopyDeckToGrave(int player, int copy, int opposingEffect);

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
