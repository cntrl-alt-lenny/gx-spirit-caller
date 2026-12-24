#include "../game/ov002_duel.h"

struct Cmd { u32 index:9; u32 player:1; u32 flag:1; u32 side:1; u32 type:4; u32 rest:16; };

extern unsigned int Card_GetType(int id);
extern int Ov002_IsCardActiveAt(int a,int b,int c);
extern int Ov002_GetRemoveInsteadMask();
extern int Ov002_GoesToGrave(int a);
extern void Ov002_QueueCommand(u16 a,u16 b,u16 c,u16 d);
extern void Ov002_QueueCardActivation(int a,int b,int c);
extern void Ov002_AddPlayerEffect(int self,int a,int b,int c);
/* The assembly leaves the unused argument unset. */
extern void func_ov002_021e2a4c(void);
extern void func_ov002_021e2b6c(void);
extern void Ov002_QueueSetSlotFlag(int a,int b,int c,int d);
extern int func_ov002_021e2fc4(int a,int b,int c);
extern void func_ov002_02244efc(int a,u32 b);
void Ov002_QueueSendDeckTop(int player,int count,int arg2,int flags) {

    int i;
    int j;
    Ov002CardWord *p;
    struct Cmd cmd;
    if ((u32)count >= data_ov002_022cf08c.players[player & 1].deckCount) count = data_ov002_022cf08c.players[player & 1].deckCount;
    Ov002_QueueCommand((u16)((player ? 0x8000 : 0) | 0x56),(u16)count,(u16)(flags | Ov002_GetRemoveInsteadMask()),(u16)arg2);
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
        cmd.side = player ^ arg2;
        cmd.player = player;
        cmd.type = type;
        cmd.index = p->player + (p->index << 1);
        cmd.flag = 0;
        if (type == 14) {
            switch (id) {
            case 0x14a5:
                Ov002_QueueCardActivation(p->player,14,p->player+(p->index<<1));
            case 0x16f9:
                Ov002_AddPlayerEffect(p->player,(u16)p->id,1,(u16)(p->player+(p->index<<1)));
                break;
            case 0x106d: case 0x1653: case 0x1655:
                if (!arg2) break;
            case 0x1185: case 0x12a2: case 0x1309: case 0x13e3: case 0x1687: case 0x16f5: case 0x17c5: case 0x19fe:
                func_ov002_021e2fc4(((player << 31) & 0x80000000) | 0x4e0000 | 0x38000000 | (u16)p->id,(u16)(p->player+(p->index << 1)),*(u32 *)&cmd);
                break;
            }
            if (Card_GetType(id)==9) {

                for (j=0;j<=4;j++) {
                    if (Ov002_IsCardActiveAt(p->player,j,0x1a8d)) Ov002_QueueSetSlotFlag(p->player,j,5,1);
                }
            }
        }
        func_ov002_02244efc(0x1c,*(u32 *)&cmd);
      i++; p++;
      } while (i<count);
    }
    func_ov002_021e2b6c();
}
