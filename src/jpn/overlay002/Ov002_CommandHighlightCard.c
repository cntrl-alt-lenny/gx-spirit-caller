#include "../game/ov002_command.h"
#include "../game/ov002_prompt.h"

extern u32 Ov002_FindCard(u32 copy);
extern int Ov002_FindInGrave(int player, int copy);
extern int Ov002_FindInRemoved(u32 player, u32 copy);
extern void Ov002_MoveGraveCopyToEnd(int player, int copy);
extern void Ov002_MoveRemovedCopyToEnd(int player, u16 copy);
extern int Ov002_StartScreenCommand(int command, int args, int b, int c);
extern int Ov002_IsScreenCommandBusy(int screen);

/* Move the cursor to a card. A card in the grave or the removed pile is first moved to the end of it. */
void Ov002_CommandHighlightCard(void) {
    int player = COMMAND_PLAYER;
    int area;
    int copy = COMMAND.b;
    int index;

    area = COMMAND.a;
    if (copy == 0) {
        index = 0;
    } else {
        index = (u16)(Ov002_FindCard(copy) >> 16);
    }
    switch (COMMAND_QUEUE.step) {
    case 0:
        if (area == GRAVE) {
            if (Ov002_FindInGrave(player, copy) != DUEL.players[player & 1].graveCount - 1) {
                Ov002_MoveGraveCopyToEnd(player, (u16)copy);
                Ov002_StartScreenCommand(SCREEN_REORDER_PILE, player, area, copy);
            }
        }
        if (area == REMOVED) {
            if (Ov002_FindInRemoved(player, copy) != DUEL.players[player & 1].removedCount - 1) {
                Ov002_MoveRemovedCopyToEnd(player, (u16)copy);
                Ov002_StartScreenCommand(SCREEN_REORDER_PILE, player, area, copy);
            }
        }
        COMMAND_QUEUE.step++;
        break;
    case 1:
        if (Ov002_IsScreenCommandBusy(SCREEN_REORDER_PILE) != 0) {
            return;
        }
        Ov002_StartScreenCommand(SCREEN_FOCUS, player, area, index);
        COMMAND_QUEUE.step++;
        break;
    case 2:
        if (Ov002_IsScreenCommandBusy(SCREEN_FOCUS) == 0) {
            COMMAND_QUEUE.active = 0;
        }
        break;
    }
}
