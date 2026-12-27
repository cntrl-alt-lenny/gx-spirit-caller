#include "game/ov002_command_ids.h"

typedef unsigned int u32;
typedef unsigned short u16;
typedef struct { u32 id:13; u32 side:1; u32 pad:8; u32 index:8; u32 rest:2; } Card;
struct State { u16 pad; u16 player:1; u16 rest:15; };
struct Event { u32 index:9; u32 side:1; u32 active:1; u32 rest:21; };
struct Entry { Card card; char pad[16]; };
struct Player { char pad[48]; struct Entry cards[5]; char tail[2004]; };
struct PlayerValue { u32 value; char rest[0x864]; };
extern struct Player data_ov002_022cf08c[];
extern struct PlayerValue data_ov002_022cf098[];
extern int Ov002_GetGravePositionByWord(int player, int id);
extern int Card_IsFusion(int id);
extern int Card_IsRoid(int id);
extern void Ov002_QueueCommand(u16 command,u16 a1,u16 a2,u16 a3);
extern void Ov002_QueueShowHandCard(int player,int copy);
extern int Ov002_IsCardActiveAt(int player,int slot,int id);
extern int Ov002_TryTriggerEffect(int trigger,int copy,int value);
extern void Ov002_RecordEvent(int event,u32 details);
int func_ov002_021d7c1c(struct State *self, u32 player, Card *card) {
    int id;
    u32 composite;
    u32 value;
    u16 side;
    u32 offset;
    u32 different;
    u32 kind;
    struct Event event;
    int i;
    if (Ov002_GetGravePositionByWord(player, (int)card) >= 0) {
        id = card->id;
        composite = card->side + (card->index << 1);
        different = self->player == player ? 0 : 1;
        side = player & 1;
        offset = side * 0x868;
        value = *(u32 *)((char *)data_ov002_022cf098 + offset);
        kind = Card_IsFusion(id) ? 0xc : 0xb;
        Ov002_QueueCommand(DUEL_CMD_MOVE_COPY, (u16)(((composite << 22) >> 16) | (side | 0x1c)),
                (u16)((side | ((kind << 27) >> 26)) | ((value << 22) >> 16)), different);
        if (Card_IsFusion(id) == 0) {
            event.side = player;
            event.active = 1;
            event.index = composite;
            Ov002_QueueShowHandCard(player, composite);
            if (Card_IsRoid(id) != 0) {
                for (i = 0; i <= 4; i++) {
                    if (Ov002_IsCardActiveAt(player,i,0x1a50) != 0) {
                        Card *c = &((struct Player *)((char *)data_ov002_022cf08c + offset))->cards[i].card;
                        Ov002_TryTriggerEffect(((u32)player << 31 & 0x80000000) | 0x34200000 | ((u32)i << 16 & 0x1f0000) | 0x1a50, (u16)(c->side + (c->index << 1)), *(u32 *)&event);
                    }
                }
            }
            Ov002_RecordEvent(0x1a, *(u32 *)&event);
        }
        return 1;
    }
    return 0;
}
