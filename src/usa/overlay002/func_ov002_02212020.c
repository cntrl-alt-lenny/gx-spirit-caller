#include "../game/ov002_duel.h"

struct Node { u16 id; u16 side:1; u16 slot:5; u16 rest:10; u16 low:6; u16 number:9; u16 high:1; };
typedef struct { u16 f0; u16 flag0:1; u16 field:5; u16 :10; } Card021c1e44;

extern int Ov002_IsTargetStillThere(struct Node *self, int idx, int *out);
extern int func_ov002_02257564(int arg0, int arg1, int arg2);
extern void Ov002_QueueAddSlotEffect(int arg0, int arg1, unsigned short arg2, int arg3, unsigned short arg4);
extern int func_ov002_021c1d64(Card021c1e44 *a0, int a1, int a2);
extern int Ov002_CanChangeControl(int a, int b, int c);
extern void func_ov002_0226b02c(int unused0, int unused1);
int func_ov002_02212020(struct Node *self) {
 int pair;
 int side;
 int slot;

 Ov002Slot *row = data_ov002_022cf08c.players[self->side & 1].slots;
 if (self->number != row[self->slot].card.index * 2 + row[self->slot].card.player) return 0;
 if (Ov002_IsTargetStillThere(self,0,&pair)) {
  side=pair & 0xff;
  slot=(u8)((u16)pair >> 8);
  if (func_ov002_02257564((int)self,side,slot)) {
   int mode=6;
   switch (self->id) {
   case 0x1243: case 0x16a2: case 0x17ff: case 0x180f: case 0x184b: case 0x1a9c: mode=7; break;
   }
   Ov002_QueueAddSlotEffect(side,slot,(u16)((u8)self->side | ((u8)self->slot << 8)),(u16)((u8)(mode & 0xf) | 0x10),0);
   if (self->id==0x1a9c && side!=self->side) {
    if (!func_ov002_021c1d64((Card021c1e44 *)self,side,slot)) {
     if (Ov002_CanChangeControl(side,slot,self->id)) func_ov002_0226b02c(side,slot);
    }
   }
   return 0;
  }
 }
 return 0;
}
