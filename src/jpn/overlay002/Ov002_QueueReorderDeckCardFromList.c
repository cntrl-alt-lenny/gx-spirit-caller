#include "game/ov002_areas.h"
#include "game/ov002_command_ids.h"

#include "../game/ov002_duel.h"


extern Ov002CardWord *Ov002_GetListCardByOrder(int order);
extern void Ov002_QueueCommand(u16 command, u16 b, u16 c, u16 d);

void Ov002_QueueReorderDeckCardFromList(int arg0) {
    int i;
    for (i = gOv002_Duel.dialogResult - 1; i >= 0; i--) {
        Ov002CardWord *a = Ov002_GetListCardByOrder(i + 1);
        u32 c = (Ov002_GetListCardByOrder(i + 1)->index << 1) + a->player;
        Ov002_QueueCommand((u16)((arg0 ? DUEL_CMD_PLAYER_BIT : 0) | DUEL_CMD_REORDER_DECK_CARD),
                DECK,
                (u16)c, 0);
    }
}
