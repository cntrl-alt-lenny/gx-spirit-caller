#include "../game/ov002_duel.h"

typedef struct { unsigned short flags, index, value, bits; unsigned char pad[0x804]; int active; unsigned int state; } State;
extern State data_ov002_022ce870;

extern unsigned char gOv002_Battle[];
extern unsigned char data_ov002_022cd65c[];

extern int func_ov002_0229acd0(int,int,int,int);
extern int Ov002_IsScreenCommandBusy(int);
extern void Ov002_WriteSlotFlag(int,int,int,int);
extern void Ov002_SetPlayerFlag(int,int,int);
extern void func_ov002_021b2b08(int,int);
extern unsigned int Card_GetType(int);
extern void func_ov002_021b0b24(int self,int arg1);

void Ov002_CommandFlipCard(void) {
 int i;
 int c;
 Ov002Slot *p;
 unsigned int id;
 int f;
 int flags; int a; int v; int b; int d;
 f = (data_ov002_022ce870.flags & 0x8000) ? 1 : 0;
 i = data_ov002_022ce870.index;
 id = data_ov002_022cf08c.players[f & 1].slots[i].card.id;
 p = &data_ov002_022cf08c.players[f & 1].slots[i];
 flags = data_ov002_022ce870.bits;
 a = flags & 1;
 b = flags & 2;
 c = flags & 4;
 d = flags & 8;
 v = data_ov002_022ce870.value;
 if (!id) { data_ov002_022ce870.active=0; return; }
 switch (data_ov002_022ce870.state) {
 case 0:
  if(a) { *(int *)(gOv002_Battle+0x24)=id; func_ov002_0229acd0(0x47,f,id,0); }
  if(c) func_ov002_0229acd0(0x47,f,id,1);
  ++data_ov002_022ce870.state;
  break;
 case 1:
  if(Ov002_IsScreenCommandBusy(0x47)) return;
  if(c) Ov002_WriteSlotFlag(f,i,1,1);
  if(b) Ov002_WriteSlotFlag(f,i,2,1);
  if(d) func_ov002_0229acd0(0x1a,(unsigned short)((f&1)|((i&31)<<1)|((v&1)<<14)|((p->value&1)<<15)),1,0);
  else func_ov002_0229acd0(0x1a,(unsigned short)((f&1)|((i&31)<<1)|(((1-p->active)&1)<<14)|((p->value&1)<<15)),b?0:1,0);
  ++data_ov002_022ce870.state;
  break;
 case 2:
  if(Ov002_IsScreenCommandBusy(0x1a)) return;
  if(!d) {
   p->active = p->active ? 0:1;
   if(p->active) p->serial=++data_ov002_022cf08c.serial;
   else {
    func_ov002_021b2b08(f,i);
    if(f==*(int *)(data_ov002_022cd65c+4) && i<=4) func_ov002_021b0b24(0x1c,1);
   }
   if(i<=4) Ov002_WriteSlotFlag(f,i,0x13,p->active);
  }
  if(c) {
   if(Card_GetType(id)==0x16) Ov002_SetPlayerFlag(f,0x1a,1);
   func_ov002_0229acd0(0x43,f,id,1);
  }
  data_ov002_022cf08c.players[f&1].slots[i].flags |= 0x100;
  ++data_ov002_022ce870.state;
  break;
 case 3:
  if(Ov002_IsScreenCommandBusy(0x43)) return;
  func_ov002_0229acd0(0x24,0,0,0);
  data_ov002_022ce870.active=0;
  break;
 }
}
