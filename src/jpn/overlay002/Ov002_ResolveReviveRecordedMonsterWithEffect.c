#include "../game/ov002_duel.h"

struct Self { u16 id; u16 player:1; u16 row:5; u16 rest:10; u16 pad4:6; u16 value:9; u16 pad5:1; char pad6[14]; int key; };
struct State { char pad[0x5a8]; int step; int saved; };
typedef struct { unsigned short w0; unsigned short bit0:1; unsigned short pad1:13; unsigned short bit14:1; unsigned short pad15:1; } S021ff3bc;

extern struct State gOv002_Chain;

struct Ov002Effect;
extern int Ov002_CanActivateSpecialSummonWithFreeZone(struct Ov002Effect *effect, struct Ov002Effect *unusedContext);
extern unsigned int Ov002_FindCard(unsigned int copy);
extern int Card_IsMonster(int id);
extern int Ov002_CanSpecialSummonFromGrave(int player,int gravePlayer,int graveIndex);
extern int Ov002_FindFreeMonsterZone(int arg0);
extern void Ov002_StartSpecialSummonAskPosition(int player, Ov002CardWord *card, int faceUp, int sourceAndFlags);
extern void Ov002_QueueAddSlotEffect(int player, int slot, unsigned short effect, int kind,
        unsigned short value);
int Ov002_ResolveReviveRecordedMonsterWithEffect(struct Self *self, struct Ov002Effect *arg) {
 int packed,side,slot;
 if (self->value != gOv002_Duel.players[self->player&1].slots[self->row].card.index*2 + gOv002_Duel.players[self->player&1].slots[self->row].card.player) return 0;
 if (gOv002_Duel.players[self->player&1].slots[self->row].active==0) return 0;
 switch(gOv002_Chain.step) {
 case 0x80:
  if(Ov002_CanActivateSpecialSummonWithFreeZone((struct Ov002Effect *)self,arg)==0) return 0;
  packed=Ov002_FindCard(self->key);
  side=packed&0xff;
  slot=(u16)((u32)packed>>16);
  if (((int)(u16)packed>>8&0xff)==0xe && Card_IsMonster(gOv002_Duel.records[self->key].id)!=0 && Ov002_CanSpecialSummonFromGrave(self->player,side,slot)!=0) {
   gOv002_Chain.saved=Ov002_FindFreeMonsterZone(self->player);
   Ov002_StartSpecialSummonAskPosition(self->player,&gOv002_Duel.players[side&1].grave[slot],1,(u32)self->id<<16);
   return 0x7f;
  }
  return 0;
 case 0x7f:
  Ov002_QueueAddSlotEffect(self->player,gOv002_Chain.saved,(u16)((u8)self->player|((u8)self->row<<8)),7,0);
 }
 return 0;
}
