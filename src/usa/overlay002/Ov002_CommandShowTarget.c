#include "../game/ov002_chain_state.h"
#include "../game/ov002_command.h"
#include "../game/ov002_card_search.h"
#include "../game/ov002_display_commands.h"
#include "../game/ov002_piles.h"
#include "../game/ov002_screen.h"

#include "../game/ov002_screen_command.h"

void Ov002_CommandShowTarget(void) {
    int player = COMMAND_PLAYER;
    int area = COMMAND.a;
    int copy = COMMAND.b;
    int ordinal = COMMAND.c;
    union { Ov002PackedTarget target; u16 raw; } rec;
    int handIndex;

    switch (COMMAND_QUEUE.step) {
    case 0:
        if (area == GRAVE) {
            if (Ov002_FindInGrave(player, copy) != DUEL.players[player & 1].graveCount - 1) {
                Ov002_MoveGraveCopyToEnd(player, (unsigned short)copy);
                Ov002_StartScreenCommand(0x16, player, area, copy);
            }
        }
        if (area == REMOVED) {
            if (Ov002_FindInRemoved(player, copy) != DUEL.players[player & 1].removedCount - 1) {
                Ov002_MoveRemovedCopyToEnd(player, (unsigned short)copy);
                Ov002_StartScreenCommand(0x16, player, area, copy);
            }
        }
        COMMAND_QUEUE.step++;
        break;
    case 1:
        if (Ov002_IsScreenCommandBusy(0x16) != 0) {
            return;
        }
        if (ordinal >= 6) {
            rec.target.player = (unsigned short)player;
            rec.target.slot = (unsigned short)area;
            rec.target.copy = (unsigned short)copy;
            rec.target.state = DUEL.records[rec.target.copy].count;
            gOv002_ExtraTargets.raw[gOv002_Chain.targetCursor] = rec.raw;
            gOv002_Chain.targetCursor = (gOv002_Chain.targetCursor + 1) & 0x7f;
        }
        if (area != HAND) {
            handIndex = 0;
        } else {
            handIndex = Ov002_FindInHand(player, copy);
        }
        Ov002_StartScreenCommand(0x17, player,
                (unsigned short)((unsigned char)area | ((unsigned char)handIndex << 8)),
                area == DECK ? 1 : 0);
        COMMAND_QUEUE.step++;
        break;
    case 2:
        if (Ov002_IsScreenCommandBusy(0x17) == 0) {
            COMMAND_QUEUE.active = 0;
        }
        break;
    }
}
