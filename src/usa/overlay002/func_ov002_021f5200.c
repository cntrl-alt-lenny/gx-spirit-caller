#include "../game/ov002_duel.h"

struct Card {
 u16 id;
 u16 player:1; u16 slot:5; u16 tag:6; u16 rest:4;
 u16 pad4:6; u16 index:9; u16 top4:1;
 u16 low6:8; u16 count:8;
 u16 value; u16 value2;
};
struct State { char pad[0x5b4]; int state; };
extern struct State data_ov002_022ce1a8;

extern int Card_GetName(int a0);
extern int Card_GetAttack(int unused0);
extern void func_ov002_021ae320(int a, int b);
extern int Ov002_GetSlotCardId(int a, int b);
extern int Ov002_GetSlotAttack(int a, int b);
extern int Ov002_GetSlotBaseAttack(int a, int b);
extern int Ov002_GetSlotLevel(int player, int slot);
extern void func_ov002_021dea38(int a, int b);
extern void Ov002_AddPlayerEffect(int player, int a, int b, int c);
extern int func_ov002_021ea2a0(struct Card *, int, int);
extern int func_ov002_021f495c(struct Card *self, int unused1);
extern int Ov002_EffectFitsSlot(int a0, int a1, int a2);
extern int Ov002_CountSlotsWhere(void *self, int (*fn)());
extern void Ov002_StartSlotSelection(int arg0, int arg1, int arg2);
extern int Ov002_IsTargetPicked(void);
extern void Ov002_FormatText(char *buf, int format, int text);
int func_ov002_021f5200(struct Card *self, int arg) {
 char buf[0x200];
 int (*callback)();
 int message;
 int player, slot;
 if (self->tag == 0x23) return 1;
 switch (data_ov002_022ce1a8.state) {
 case 0:
  message = 0;
  callback = Ov002_EffectFitsSlot;
  switch (self->id) {
  case 0xfe0: message=0xfe0; break;
  case 0x167d: message=0xfc9; break;
  case 0x1713: message=0xfc9; break;
  case 0x187e: message=0x13c3; break;
  case 0x192a: callback=func_ov002_021ea2a0; break;
  case 0x19b5: message=0x18f6; break;
  case 0x1b1e: message=0x194d; break;
  case 0x1b1f: message=0x19a7; break;
  }
  if (!Ov002_CountSlotsWhere(self,callback)) return 1;
  if (message) {
   Ov002_FormatText(buf,0x13,Card_GetName(message));
   func_ov002_021ae320(self->player, (int)buf);
  } else {
   func_ov002_021ae320(self->player,0x12);
  }
  Ov002_StartSlotSelection(self->player,self->id,(int)callback);
  ++data_ov002_022ce1a8.state;
  return 0;
 case 1:
  if (Ov002_IsTargetPicked()) {
   slot=data_ov002_022cf08c.selectedArea+data_ov002_022cf08c.selectedIndex;
   player=data_ov002_022cf08c.selectedPlayer;
   switch(self->id) {
   case 0xfff: self->value=(Ov002_GetSlotAttack(player,slot)+1)>>1; break;
   case 0x14e4: self->value=Ov002_GetSlotAttack(player,slot); self->count++; break;
   case 0x140b: case 0x15a3: self->value=Ov002_GetSlotLevel(player,slot); break;
   case 0x1768: self->value=Ov002_GetSlotLevel(player,slot)+3; self->count++; break;
   case 0x1708: self->value2=Ov002_GetSlotCardId(player,slot); break;
   case 0x1927: {
    Ov002Slot *entry = data_ov002_022cf08c.players[player&1].slots;
    self->value2=entry[slot].card.index*2+entry[slot].card.player;
    break;
   }
   case 0x1929: self->value=Ov002_GetSlotBaseAttack(player,slot); break;
   case 0x1855: case 0x19a5:
    self->value=Ov002_GetSlotBaseAttack(player,slot);
    func_ov002_021f495c(self,arg); break;
   case 0x1a2b: case 0x1a2c: case 0x1a2d: case 0x1a2e: case 0x1a61: case 0x1aa0:
    func_ov002_021f495c(self,arg); break;
   case 0x1af7: {
    Ov002Slot *entry = &data_ov002_022cf08c.players[player&1].slots[slot];
    self->value=(Card_GetAttack(entry->card.id)+1)>>1;
    if (self->tag != 0x23) Ov002_AddPlayerEffect(self->player,self->id,1,self->index);
    break;
   }
   }
   func_ov002_021dea38(player,slot);
   return 1;
  }
  --data_ov002_022ce1a8.state;
  return 0;
 }
 return 0;
}
