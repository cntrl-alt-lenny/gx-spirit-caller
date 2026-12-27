#include "../game/ov002_duel.h"

typedef struct {
 unsigned short id;
 unsigned short side:1;
 unsigned short rest:15;
 unsigned int pad;
 unsigned short masks[2];
 unsigned short count;
} Self;
typedef struct { char pad[0x5b4]; int state; } State;
extern State data_ov002_022ce1a8;

extern int Ov002_CountFittingSlots(void *effect);
extern void Ov002_ShowPrompt(int player, int text);
extern void Ov002_StartSlotSelection(int player, int selectionCard, int filter);
extern int Ov002_IsTargetPicked(void);
extern int Ov002_EffectFitsUnmarkedSlot(void *effect, int player, int slot);
extern int Ov002_StartScreenCommand(int command, int args, int c, int d);
extern int Ov002_TributeOwnSlots(int arg0, int arg1);
int Ov002_StartDeSpellGermWeapon(Self *self) {
 int side;
 int row;
 int count;
 unsigned int limit;
 Ov002Slot *entry;
 count = Ov002_CountFittingSlots(self);
 limit = data_ov002_022cf08c.players[(1-self->side)&1].deckCount;
 if ((unsigned int)count >= limit) count = limit;
 switch (data_ov002_022ce1a8.state) {
 case 0:
  self->masks[1]=0;
  self->masks[0]=0;
  self->count=0;
  if (count == 0) return 0;
  Ov002_ShowPrompt(self->side,0x74);
  data_ov002_022ce1a8.state++;
  return 0;
 case 1:
  Ov002_StartSlotSelection(self->side,self->id,(int)Ov002_EffectFitsUnmarkedSlot);
  data_ov002_022ce1a8.state++;
  return 0;
 case 2:
  if (Ov002_IsTargetPicked()) {
   side=data_ov002_022cf08c.selectedPlayer;
   row=data_ov002_022cf08c.selectedArea;
   row+=data_ov002_022cf08c.selectedIndex;
   entry=data_ov002_022cf08c.players[side&1].slots;
   Ov002_StartScreenCommand(0x28,side,row,entry[row].card.index*2+entry[row].card.player);
   self->masks[side]|=1<<row;
   self->count++;
   if (self->count >= count) data_ov002_022ce1a8.state++;
   else data_ov002_022ce1a8.state--;
   return 0;
  }
  if (self->count == 0) {
   Ov002_StartScreenCommand(0x29,0,0,0);
   data_ov002_022ce1a8.state=0;
   return 0;
  }
  data_ov002_022ce1a8.state++;
  return 0;
 case 3:
  Ov002_TributeOwnSlots(self->side,self->masks[0]|(self->masks[1]<<16));
  return 1;
 }
 return 0;
}
