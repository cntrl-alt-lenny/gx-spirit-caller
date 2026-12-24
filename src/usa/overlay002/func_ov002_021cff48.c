/* func_ov002_021cff48: handle the command that counts the turns of a card on the field. */
#include "../game/ov002_duel.h"

struct State { u16 flags, slot, counting, amount; char pad[0x804]; int active, phase; };
extern struct State data_ov002_022ce870;
extern int func_02030e50(int id);
extern int Ov002_FindCopyByCardId(int a,u32 b);
extern int Ov002_GetSlotCardId(int player, int idx);
extern int func_ov002_0229acd0(int a, int b, int c, int d);
extern int Ov002_IsScreenCommandBusy(int arg);
void func_ov002_021cff48(void) {
 int player;
 int slot;
 int flag;
 int amount;
 int id;
 player=(data_ov002_022ce870.flags&0x8000)?1:0;
 slot=data_ov002_022ce870.slot;
 flag=data_ov002_022ce870.counting;
 amount=data_ov002_022ce870.amount;
 if(amount>0) {
  if(data_ov002_022ce870.phase==0) {
   id=Ov002_FindCopyByCardId(player,slot);
   func_ov002_0229acd0(0x23,(u16)((u8)player|0x1000),amount,id);
   data_ov002_022ce870.phase++;
   return;
  }
  if(Ov002_IsScreenCommandBusy(0x23)) return;
 } else {
  id=Ov002_GetSlotCardId(player,slot);
  if(id && func_02030e50(id)) {
   if(flag) {
    if(data_ov002_022ce870.phase==0) {
     u16 count = data_ov002_022cf08c.players[player & 1].slots[slot].counter;
     data_ov002_022cf08c.players[player & 1].slots[slot].counter++;
     Ov002CardWord *card = &data_ov002_022cf08c.players[player & 1].slots[slot].card;
     func_ov002_0229acd0(0x23,(u16)((u8)player|((u8)slot<<8)),count+1,card->index*2+card->player);
     data_ov002_022ce870.phase++;
     return;
    }
    if(Ov002_IsScreenCommandBusy(0x23)) return;
   } else data_ov002_022cf08c.players[player & 1].slots[slot].counter = 0;
  }
 }
 func_ov002_0229acd0(0x24,0,0,0);
 data_ov002_022ce870.active=0;
}
