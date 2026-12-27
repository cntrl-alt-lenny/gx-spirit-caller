#include "game/ov002_areas.h"
#include "game/ov002_command_ids.h"

#include "../game/ov002_duel.h"

struct Event { u32 copy:9; u32 player:1; u32 flag:1; u32 side:1; u32 type:4; u32 rest:16; };

extern unsigned int Card_GetType(int id);
extern int Ov002_IsCardActiveAt(int player,int slot,int id);
extern int Ov002_GetRemoveInsteadMask();
extern int Ov002_GoesToGrave(int a);
extern void Ov002_QueueCommand(u16 command,u16 b,u16 c,u16 d);
extern void Ov002_QueueCardActivation(int player,int area,int copy);
extern void Ov002_AddPlayerEffect(int player,int a,int b,int c);
extern void func_ov002_021e2a4c(void);
extern void func_ov002_021e2b6c(void);
extern void Ov002_QueueSetSlotFlag(int player,int slot,int bit,int enabled);
extern int Ov002_TryTriggerEffect(int trigger,int copy,int value);
extern void Ov002_RecordEvent(int event,u32 details);
void Ov002_QueueSendDeckTop(int player,int count,int arg2,int flags) {

    int i;
    int j;
    Ov002CardWord *p;
    struct Event event;
    if ((u32)count >= data_ov002_022cf08c.players[player & 1].deckCount) count = data_ov002_022cf08c.players[player & 1].deckCount;
    Ov002_QueueCommand((u16)((player ? DUEL_CMD_PLAYER_BIT : 0) | DUEL_CMD_SEND_DECK_TOP),
            (u16)count,(u16)(flags | Ov002_GetRemoveInsteadMask()),(u16)arg2);
    func_ov002_021e2a4c();
    i=0;
    if (count > 0) {
      p=data_ov002_022cf08c.players[player & 1].deck;
      do {
        int id = p->id;
        int type = flags ? 15 : 14;
        if (!flags) {
            if (Ov002_GoesToGrave(p->player + (p->index << 1)) == 0) type=15;
        }
        event.side = player ^ arg2;
        event.player = player;
        event.type = type;
        event.copy = p->player + (p->index << 1);
        event.flag = 0;
        if (type == 14) {
            switch (id) {
            case 0x14a5:
                Ov002_QueueCardActivation(p->player,GRAVE,p->player+(p->index<<1));
            case 0x16f9:
                Ov002_AddPlayerEffect(p->player,(u16)p->id,1,(u16)(p->player+(p->index<<1)));
                break;
            case 0x106d: case 0x1653: case 0x1655:
                if (!arg2) break;
            case 0x1185: case 0x12a2: case 0x1309: case 0x13e3: case 0x1687: case 0x16f5: case 0x17c5: case 0x19fe:
                Ov002_TryTriggerEffect(((player << 31) & 0x80000000) | 0x4e0000 | 0x38000000 |
                        (u16)p->id,(u16)(p->player+(p->index << 1)),*(u32 *)&event);
                break;
            }
            if (Card_GetType(id)==9) {

                for (j=0;j<=4;j++) {
                    if (Ov002_IsCardActiveAt(p->player,j,0x1a8d)) Ov002_QueueSetSlotFlag(p->player,j,5,1);
                }
            }
        }
        Ov002_RecordEvent(0x1c,*(u32 *)&event);
      i++; p++;
      } while (i<count);
    }
    func_ov002_021e2b6c();
}
