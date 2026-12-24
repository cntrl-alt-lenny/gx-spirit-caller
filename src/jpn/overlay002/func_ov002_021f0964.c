#include "../game/ov002_duel.h"

struct Self { u16 id; u16 side:1; u16 slot:5; u16 pad:6; u16 mode:2; u16 top:2; u16 low:6; u16 value:9; u16 high:1; u16 low6:8; u16 f6:8; u16 f8; u16 f10; };
struct Cmd { u16 id; u16 side:1; u16 slot:5; u16 pad:6; u16 mode:2; u16 top:2; u16 low:6; u16 value:9; u16 high:1; int rest[4]; };

extern int func_ov002_021c22cc(int player,int index);
extern int Ov002_SlotHasAttribute(int a,int b,int bit);
extern int Ov002_SlotMatchesCardId(int a,int b,int c);
extern int Ov002_GetSlotType(int player, int slot);
extern int func_ov002_021e788c(void *self,int player,int idx);
extern int Ov002_GetSlotCardId(int a,int b);
extern unsigned int Card_GetType(int id);
extern int Card_IsRoid(int x);
extern int func_0202f3bc(int x);
int func_ov002_021f0964(struct Self *self,int player,int idx) {
 if(idx>=5) return 0;
 if(self->side!=player) return 0;
 if(data_ov002_022cf08c.players[player&1].slots[idx].active==0) return 0;
 switch(self->id) {
 case 0x17e1:
  if(func_ov002_021c22cc(player,idx)==0) return 0;
  { Ov002Slot *s = &data_ov002_022cf08c.players[player&1].slots[idx];
    if(s->card.index*2+s->card.player==self->value) return 0; }
  return Ov002_SlotHasAttribute(player,idx,4);
 case 0x180e:
  if(func_ov002_021c22cc(player,idx)==0) return 0;
  return Ov002_SlotMatchesCardId(player,idx,0x1806);
 case 0x1938:
  if(Ov002_GetSlotType(player,idx)!=15) return 0;
  if(self->f8!=0) {
   struct Cmd cmd; int *z=(int *)&cmd;
   z[0]=0; z[1]=0; z[2]=0; z[3]=0; z[4]=0; z[5]=0;
   cmd.side=(u16)player; cmd.slot=11; cmd.id=self->f8;
   cmd.value=self->f10; cmd.mode=0;
   if(func_ov002_021e788c(&cmd,player,idx)!=1) return 0;
  }
  return 1;
 case 0x1979:
  if(self->f6) {
   struct Cmd cmd; int *z=(int *)&cmd;
   z[0]=0; z[1]=0; z[2]=0; z[3]=0; z[4]=0; z[5]=0;
   cmd.side=(u16)player; cmd.slot=11;
   cmd.id=data_ov002_022cf08c.records[self->f10].id;
   cmd.value=self->f10; cmd.mode=0;
   if(func_ov002_021e788c(&cmd,player,idx)!=1) return 0;
  }
  return 1;
 case 0x1a5b:
  if(Card_GetType(data_ov002_022cf08c.players[player&1].slots[idx].card.id)==7) {
   if(Card_IsRoid(Ov002_GetSlotCardId(player,idx))!=0) return 1;
  }
  return 0;
 case 0x1a76:
  return func_0202f3bc(Ov002_GetSlotCardId(player,idx));
 }
 return 1;
}
