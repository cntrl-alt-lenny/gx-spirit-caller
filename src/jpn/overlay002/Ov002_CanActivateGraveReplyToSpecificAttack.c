#include "../game/ov002_duel.h"

struct Node { u16 id; u16 owner:1; u16 rest:15; };
struct State { int side; int player; int mode; char pad[20]; int slot; };
struct List { char pad[0x5d4]; unsigned count; char pad2[4]; unsigned char types[32]; int active[32]; };
extern struct State gOv002_Battle;
extern struct List data_ov002_022ce1a8;

extern int Ov002_FindLastInGraveById(int player, int arg1);
extern int Ov002_CanRemoveFromGrave(int arg0, int arg1);
extern int Ov002_GetSlotCardId(int player, int slot);
extern int func_0202f478(int card);
extern int func_0202f4ac(int card);
int Ov002_CanActivateGraveReplyToSpecificAttack(struct Node *self) {
 unsigned i;
 if (Ov002_FindLastInGraveById(self->owner,self->id)<0) return 0;
 if (Ov002_CanRemoveFromGrave(self->owner,self->owner)==0) return 0;
 for (i=0; i<data_ov002_022ce1a8.count; i++) {
  if (data_ov002_022ce1a8.types[i]==0x12 && data_ov002_022ce1a8.active[i]!=0 &&
      gOv002_Battle.side==1-self->owner && gOv002_Battle.mode==0 &&
      data_ov002_022cf08c.players[gOv002_Battle.player & 1].slots[gOv002_Battle.slot].active!=0) {
   switch (self->id) {
   case 0x1aac:
    if (func_0202f478(Ov002_GetSlotCardId(gOv002_Battle.player,gOv002_Battle.slot))==0) return 0;
    break;
   case 0x1b2c:
    if (func_0202f4ac(Ov002_GetSlotCardId(gOv002_Battle.player,gOv002_Battle.slot))==0) return 0;
    break;
   }
   return 1;
  }
 }
 return 0;
}
