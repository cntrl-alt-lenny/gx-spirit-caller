#include "game/ov002_command_ids.h"

#include "../game/ov002_duel.h"

union Event { u32 raw; struct { u32 key:9; u32 side:1; u32 flag:1; u32 :21; } bits; };

extern void Ov002_QueueCommand(u16 command,u16 a1,u16 a2,u16 a3);
extern void Ov002_QueueShowHandCard(int player,int copy);
extern int Ov002_TryTriggerEffect(int trigger,int copy,int value);
extern void Ov002_RecordEvent(int event,u32 details);
int Ov002_QueueMoveCopyDeckToHand(int arg0, Ov002CardWord *rec, int arg2) {
    u32 side = arg0 & 1;
    u32 key = rec->index * 2 + rec->player;
    u32 i = 0;
    if (i < data_ov002_022cf08c.players[side].deckCount) {
        Ov002Player *s = &data_ov002_022cf08c.players[side];
        Ov002CardWord *p = s->deck;
        do {
            if (key == p->index * 2 + p->player) {
                union Event event;
                u32 value = data_ov002_022cf08c.players[side].handCount;
                event.bits.side = arg0;
                event.bits.flag = 1;
                event.bits.key = key;
                Ov002_QueueCommand(DUEL_CMD_MOVE_COPY, (u16)(((u32)(key << 22) >> 16) | (side |
                        0x1a)), (u16)(((u32)(value << 22) >> 16) | (side | 0x16)), 0);
                if (arg2 != 0) Ov002_QueueShowHandCard(arg0,key);
                { int id = rec->id;
                switch (id) { case 0x17cc: Ov002_TryTriggerEffect(((arg0 << 31) & 0x80000000) | 0x500000 | (u16)id, (u16)key, 0); break; } }
                Ov002_RecordEvent(0x1a,event.raw);
                return 1;
            }
            i++;
            p++;
        } while (i < s->deckCount);
    }
    return 0;
}
