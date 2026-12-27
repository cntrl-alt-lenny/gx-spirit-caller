#include "game/ov002_areas.h"
#include "game/ov002_command_ids.h"

#include "../game/ov002_duel.h"

extern int Card_HasSameName(int first, int second);
extern void Ov002_QueueCommand(u16 command, u16 b, u16 c, u16 d);
extern void Ov002_RecordEvent(int event, u32 details);
void Ov002_QueueRemoveFromPlayByDeckId(int arg0, int arg1, int arg2, int arg3) {
    Ov002CardWord *q;
    int count;
    u32 i;
    u32 j;
    Ov002CardWord *p;
    Ov002Player *s;
    count = 0; i = 0;
    if (i < data_ov002_022cf08c.players[arg0 & 1].deckCount) {
      s = &data_ov002_022cf08c.players[arg0 & 1]; p = s->deck;
      do {
        if (Card_HasSameName(p->id, arg1)) {
            if (arg2 == 0 && count != 0) break;
            int flag = arg3 ? 1 : 0;
            int packed = (arg0 ? DUEL_CMD_PLAYER_BIT : 0) | DUEL_CMD_REMOVE_FROM_PLAY;
            u32 copy = p->player + (p->index << 1);
            count++;
            Ov002_QueueCommand((u16)packed, DECK, (u16)flag, (u16)copy);
        }
        p++; i++;
      } while (i < s->deckCount);
    }
    j = 0;
    if (j < data_ov002_022cf08c.players[arg0 & 1].extraCount) {
      s = &data_ov002_022cf08c.players[arg0 & 1]; q = s->extra;
      do {
        if (Card_HasSameName(q->id, arg1)) {
            if (arg2 == 0 && count != 0) break;
            int flag = arg3 ? 1 : 0;
            int packed = (arg0 ? DUEL_CMD_PLAYER_BIT : 0) | DUEL_CMD_REMOVE_FROM_PLAY;
            u32 copy = q->player + (q->index << 1);
            count++;
            Ov002_QueueCommand((u16)packed, EXTRA_DECK, (u16)flag, (u16)copy);
        }
        q++; j++;
      } while (j < s->extraCount);
    }
    if (count) Ov002_RecordEvent(0x24, 0);
}
