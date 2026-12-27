#include "game/ov002_choice_ids.h"
#include "../game/ov002_duel.h"

typedef struct {
 unsigned short id;
 unsigned short side:1;
 unsigned short index:5;
 unsigned short rest:10;
 unsigned int pad;
 unsigned short masks[2];
 unsigned short count;
} Self;
typedef struct { char pad[0x5b4]; int state; } State;
extern State data_ov002_022ce1a8;

extern int data_ov002_022cd664[];
extern void Ov002_ShowPrompt(int player, int text);
extern void Ov002_SendSlotsWithoutSourceId(unsigned short *p, int arg1);
extern int Ov002_EffectFitsUnmarkedSlot(void *effect, int player, int slot);
extern int Ov002_EffectFitsSlot(int effect, int player, int slot);
extern int Ov002_CountSlotsWhere(void *effect, int (*test)());
extern void Ov002_StartSlotSelection(int player, int selectionCard, int filter);
extern int Ov002_IsTargetPicked(void);
extern void Ov002_RecordSelectedAction(int player, int area, int index, int action);
int Ov002_StartEmergencyProvisions(Self *self, Self *other) {
 int row, index, extra;
 switch (data_ov002_022ce1a8.state) {
 case 0:
  self->masks[1]=0;
  self->masks[0]=0;
  self->count=0;
  Ov002_ShowPrompt(self->side,MSG_SEND_TO_GRAVE);
  data_ov002_022ce1a8.state++;
 case 1:
  if (data_ov002_022cd664[self->side] == 1 && self->side == other->side && Ov002_EffectFitsSlot((int)self,other->side,other->index)) {
   data_ov002_022cf08c.selectionPlayer=self->side;
   Ov002_RecordSelectedAction(other->side,other->index,0,0xb);
   data_ov002_022ce1a8.state++;
   return 0;
  }
  Ov002_StartSlotSelection(self->side,self->id,(int)Ov002_EffectFitsUnmarkedSlot);
  data_ov002_022ce1a8.state++;
  return 0;
 case 2:
  if (Ov002_IsTargetPicked()) {
   row=data_ov002_022cf08c.selectedPlayer;
   index=data_ov002_022cf08c.selectedArea;
   extra=data_ov002_022cf08c.selectedIndex;
   self->count++;
   index += extra;
   self->masks[row] |= 1 << index;
   if (data_ov002_022cd664[self->side] == 1) {
    data_ov002_022ce1a8.state++;
    return 0;
   }
   if (Ov002_CountSlotsWhere(self,Ov002_EffectFitsUnmarkedSlot) == 0) {
    data_ov002_022ce1a8.state++;
    return 0;
   }
   data_ov002_022ce1a8.state--;
   return 0;
  }
  if (self->count == 0) {
   data_ov002_022ce1a8.state=0;
   return 0;
  }
  data_ov002_022ce1a8.state++;
  return 0;
 case 3:
  Ov002_SendSlotsWithoutSourceId((unsigned short *)self,self->masks[0]|(self->masks[1]<<16));
  self->masks[0]=self->count;
  data_ov002_022ce1a8.state++;
  return 0;
 }
 return 1;
}
