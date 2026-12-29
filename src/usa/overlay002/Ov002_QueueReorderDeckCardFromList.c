#include "game/ov002_areas.h"
#include "game/ov002_command_ids.h"
#include "../game/ov002_list_actions.h"
#include "../game/ov002_queue.h"
#include "../game/ov002_queue_moves.h"

#include "../game/ov002_duel.h"

void Ov002_QueueReorderDeckCardFromList(int player) {
    int i;
    for (i = gOv002_Duel.dialogResult - 1; i >= 0; i--) {
        Ov002CardWord *card = Ov002_GetListCardByOrder(i + 1);
        u32 copy = (Ov002_GetListCardByOrder(i + 1)->index << 1) + card->player;
        Ov002_QueueCommand((u16)((player ? DUEL_CMD_PLAYER_BIT : 0) | DUEL_CMD_REORDER_DECK_CARD),
                DECK, (u16)copy, 0);
    }
}
