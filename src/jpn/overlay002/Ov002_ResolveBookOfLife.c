#include "game/ov002_areas.h"
#include "../game/ov002_duel.h"

struct S021ff3bc { u16 w0; u16 bit0:1; u16 pad1:13; u16 bit14:1; u16 pad15:1; };
struct Node0223def4 { char pad[8]; u16 arr8[5]; u16 f18; };
struct State { char pad[0x5a8]; int state; };
extern struct State data_ov002_022ce1a8;

extern int Ov002_CanActivateSpecialSummonWithFreeZone(struct S021ff3bc *effect, int);
extern int Ov002_GetTargetCopy(struct Node0223def4 *effect, int index);
extern unsigned int Ov002_FindCard(int copy);
extern int func_ov002_021c3304(int player,int gravePlayer,int graveIndex);
extern int Ov002_CanRemoveFromGrave(int arg0,int arg1);
extern void func_ov002_0227acc8(int player, void *card, int faceUp, int sourceAndFlags);
extern void Ov002_QueueRemoveFromPlayByGraveCopy(int player,void *card,int opposing);
int Ov002_ResolveBookOfLife(struct S021ff3bc *self, int unused) {
 switch(data_ov002_022ce1a8.state) {
 case 0x80:
  if(Ov002_CanActivateSpecialSummonWithFreeZone(self,unused)) {
   unsigned int word=Ov002_FindCard(Ov002_GetTargetCopy((struct Node0223def4 *)self,0));
   int lo=(u8)word;
   int kind=(u8)((u16)word >> 8);
   int index=(u16)(word >> 16);
   if(kind==GRAVE && func_ov002_021c3304(self->bit0,lo,index)) {
    func_ov002_0227acc8(self->bit0,&data_ov002_022cf08c.players[lo & 1].grave[index],1,0);
   }
  }
  return 0x7f;
 case 0x7f:
  if(Ov002_CanRemoveFromGrave(self->bit0,1-self->bit0)) {
   unsigned int word=Ov002_FindCard(Ov002_GetTargetCopy((struct Node0223def4 *)self,1));
   int kind=(u8)((u16)word >> 8);
   if(kind==GRAVE) {
    int lo=(u8)word;
    int index=(u16)(word >> 16);
    Ov002CardWord *card = &data_ov002_022cf08c.players[lo & 1].grave[index];
    Ov002_QueueRemoveFromPlayByGraveCopy(card->player,card,self->bit0 != card->player);
   }
  }
  return 0x7e;
 }
 return 0;
}
