/* func_ov002_021d0028: handle the command that counts the turns of a card on the field. */
#include "game/ov002_duel.h"

struct State { u16 flags, slot, counting, amount; char pad[0x804]; int active, phase; };
extern struct State data_ov002_022ce950;
extern int func_02030ea4(int id);
extern int func_ov002_021b97d4(int a,u32 b);
extern int func_ov002_021b9ecc(int player, int idx);
extern int func_ov002_0229ade0(int a, int b, int c, int d);
extern int func_ov002_0229c7f8(int arg);
void func_ov002_021d0028(void) {
 int player;
 int slot;
 int flag;
 int amount;
 int id;
 player=(data_ov002_022ce950.flags&0x8000)?1:0;
 slot=data_ov002_022ce950.slot;
 flag=data_ov002_022ce950.counting;
 amount=data_ov002_022ce950.amount;
 if(amount>0) {
  if(data_ov002_022ce950.phase==0) {
   id=func_ov002_021b97d4(player,slot);
   func_ov002_0229ade0(0x23,(u16)((u8)player|0x1000),amount,id);
   data_ov002_022ce950.phase++;
   return;
  }
  if(func_ov002_0229c7f8(0x23)) return;
 } else {
  id=func_ov002_021b9ecc(player,slot);
  if(id && func_02030ea4(id)) {
   if(flag) {
    if(data_ov002_022ce950.phase==0) {
     u16 count = data_ov002_022cf16c.players[player & 1].slots[slot].counter;
     data_ov002_022cf16c.players[player & 1].slots[slot].counter = data_ov002_022cf16c.players[player & 1].slots[slot].counter + 1;
     Ov002CardWord *card = &data_ov002_022cf16c.players[player & 1].slots[slot].card;
     func_ov002_0229ade0(0x23,(u16)((u8)player|((u8)slot<<8)),count+1,card->index*2+card->player);
     data_ov002_022ce950.phase++;
     return;
    }
    if(func_ov002_0229c7f8(0x23)) return;
   } else data_ov002_022cf16c.players[player & 1].slots[slot].counter = 0;
  }
 }
 func_ov002_0229ade0(0x24,0,0,0);
 data_ov002_022ce950.active=0;
}
