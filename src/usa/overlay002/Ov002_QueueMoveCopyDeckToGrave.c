#include "game/ov002_areas.h"
#include "game/ov002_command_ids.h"

#include "../game/ov002_duel.h"

union Event {
    u32 value;
    struct {
        u32 copy : 9;
        u32 player : 1;
        u32 flag : 1;
        u32 sourcePlayer : 1;
        u32 kind : 4;
        u32 rest : 16;
    } b;
};

extern unsigned int Card_GetType(int id);
extern int Card_IsFusion(int id);
extern int Ov002_IsCardActiveAt(int player,int slot,int id);
extern void Ov002_QueueCommand(u16 command,u16 a1,u16 a2,u16 a3);
extern void Ov002_QueueCardActivation(int player,int area,int copy);
extern void Ov002_AddPlayerEffect(int player,int a,int b,int c);
extern void Ov002_QueueSetSlotFlag(int player,int slot,int bit,int enabled);
extern int Ov002_TryTriggerEffect(int trigger,int copy,int value);
extern void Ov002_RecordEvent(int event,u32 details);
void Ov002_QueueMoveCopyDeckToGrave(int arg0,int copy,int arg2) {
    int player;
    int id;
    id = data_ov002_022cf08c.records[copy].id;
    player = copy & 1;
    union Event event;

    int kind = Card_IsFusion(id) ? 12 : 13;
    event.b.sourcePlayer = arg0 ^ arg2;
    event.b.player = arg0;
    event.b.kind = GRAVE;
    event.b.copy = copy;
    event.b.flag = 0;

    Ov002_QueueCommand(DUEL_CMD_MOVE_COPY, (u16)((arg0 & 1) | ((kind & 31) << 1) |
            ((copy & 1023) << 6)), (player & 1) | 0x5c, arg2 ? 1 : 0);
    switch (id) {
    case 0x14a5:
        Ov002_QueueCardActivation(player,GRAVE,copy);
    case 0x16f9:
        Ov002_AddPlayerEffect(player,(u16)id,1,(u16)copy);
        break;
    case 0x106d: case 0x1653: case 0x1655:
        if (!arg2) break;
    case 0x1185: case 0x12a2: case 0x1309: case 0x13e3: case 0x1687: case 0x16f5: case 0x17c5: case 0x19fe:
        Ov002_TryTriggerEffect(((player << 31) & 0x80000000) | 0x4e0000 | 0x38000000 | (u16)id,
                (u16)copy,event.value);
        break;
    }
    if (Card_GetType(id) == 9) {
        int i;
        for (i=0;i<=4;i++) {
            if (Ov002_IsCardActiveAt(player,i,0x1a8d)) Ov002_QueueSetSlotFlag(player,i,5,1);
        }
    }
    Ov002_RecordEvent(0x1c,event.value);
}
