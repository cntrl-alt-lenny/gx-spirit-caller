#include "../game/ov002_duel.h"

typedef union { u32 bits; struct { u32 value:9; u32 player:1; u32 index:4; u32 flag:1; u32 empty:1; u32 extra:1; u32 zero:1; u32 pad:14; } b; } Command;

extern unsigned int Card_GetType(int id);
extern int Card_GetFlipKind(int id);
extern int Ov002_CountActiveCards(int id);
extern int Ov002_IsUnaffectedBySpell(int a,int b,int c);
extern int Ov002_IsUnaffectedByTrap(int a,int b,int c);
extern void Ov002_QueueCommand(u16 a,u16 b,u16 c,u16 d);
extern void Ov002_QueueAddSlotEffect(int arg0, int arg1, unsigned short arg2, int arg3, unsigned short arg4);
extern int func_ov002_021e2fc4(int a,int b,int c);
extern void func_ov002_02244efc(int a,u32 b);
void Ov002_QueueFlipCard(int player,int index,int active,int card,int extra) {
    int id = data_ov002_022cf08c.players[player & 1].slots[index].card.id;
    int noCard = card == 0;
    int empty;
    Command cmd;
    int send;
    if (Card_GetType(card) == 0x17) {
        if (Ov002_IsUnaffectedByTrap(player,index,extra)) return;
    } else if (Card_GetType(card) == 0x16) {
        if (Ov002_IsUnaffectedBySpell(player,index,extra)) return;
    }
    if (id == 0) return;
    empty = data_ov002_022cf08c.players[player & 1].slots[index].active == 0;
    cmd.b.player = player;
    cmd.b.index = index;
    cmd.b.flag = data_ov002_022cf08c.players[player & 1].slots[index].value;
    cmd.b.empty = empty;
    cmd.b.value = data_ov002_022cf08c.players[player & 1].slots[index].card.player + (data_ov002_022cf08c.players[player & 1].slots[index].card.index << 1);
    cmd.b.extra = extra;
    cmd.b.zero = 0;
    if (active) active = active <= Card_GetFlipKind(id);
    send = 0;
    if (noCard && index < 5 && empty) send = 1;
    Ov002_QueueCommand((u16)((player ? 0x8000 : 0) | 0x35), (u16)index, (u16)(data_ov002_022cf08c.players[player & 1].slots[index].active == 0), (u16)send);
    if (index >= 5) return;
    if (empty) {
        if ((id == 0x1174 || id == 0x133b) && (noCard || active) && !Ov002_CountActiveCards(0x148e)) {
            Ov002_QueueAddSlotEffect(player,index,0x1174,2,0);
        }
        if (active) {
data_ov002_022cf08c.players[player & 1].slots[index].active = 1;
            func_ov002_021e2fc4((((((u32)player << 31) & 0x80000000) | 0x8200000) | 0x10000000) | ((index << 16) & 0x1f0000) | (u16)id,(u16)cmd.b.value,cmd.bits);
            data_ov002_022cf08c.players[player & 1].slots[index].active = 0;
        }
        func_ov002_02244efc(0xc,cmd.bits);
    } else {
        func_ov002_02244efc(9,cmd.bits);
    }
}
