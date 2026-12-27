#include "game/ov002_areas.h"
#include "game/ov002_command_ids.h"

#include "../game/ov002_duel.h"

struct E { u32 f2 : 13; u32 lo : 1; u32 f1 : 8; u32 hi : 8; u32 f0 : 2; };

extern struct E *Ov002_GetListCardByOrder(int order);
extern void Ov002_QueueCommand(u16 command, u16 b, u16 c, u16 d);

void Ov002_QueueReorderDeckCardFromList(int arg0) {
    int i;
    for (i = data_ov002_022cf08c.dialogResult - 1; i >= 0; i--) {
        struct E *a = Ov002_GetListCardByOrder(i + 1);
        u32 c = (Ov002_GetListCardByOrder(i + 1)->hi << 1) + a->lo;
        Ov002_QueueCommand((u16)((arg0 ? DUEL_CMD_PLAYER_BIT : 0) | DUEL_CMD_REORDER_DECK_CARD),
                DECK,
                (u16)c, 0);
    }
}
