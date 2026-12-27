#include "game/ov002_command_ids.h"

#include "../game/ov002_duel.h"

struct Card { u16 id; u16 flags; u16 pad:2; u16 blocked:1; u16 rest:13; };
struct node { char pad[8]; u16 arr8[5]; u16 f18; };
struct Node;
typedef struct { u16 f0; u16 flag0:1; u16 field:5; u16 rest:10; } Card021c1e44;
struct Ov002Self;
struct State { char pad[0x5a8]; int mode; };
struct Context { int player, other; char pad[0x18]; int otherSlot; };
struct Player { int copy; char tail[0x34]; };
extern struct State data_ov002_022ce1a8;

extern struct Context gOv002_Battle;
extern struct Player data_ov002_022cd34c[];

extern int Ov002_IsTargetStillThere(struct Node *self,int idx,int *out);
extern u16 Ov002_GetTargetSlot(struct node *arg0,int arg1);
extern int func_ov002_021c1d64(Card021c1e44 *a0,int a1,int a2);
extern void Ov002_QueueCommand(u16 command,u16 a1,u16 a2,u16 a3);
extern void Ov002_QueueSetDuelFlag(int bit,int val);
extern int Ov002_TryChangePosition(struct Ov002Self *self,int player,int idx,int arg3,int arg4);
extern int Ov002_PassesAttackRestrictions(int a,int b,int mode);
extern int func_ov002_021c023c(int player,int slot);
extern int func_ov002_021c026c(int a,int b,int c);
extern int Ov002_CanAttackMonster(int a,int b,int c,int d,int mode);
extern void Ov002_RequestDamageStep(unsigned int markAttackUsed);
int Ov002_ResolveDarkSpiritOfTheSilent(struct Card *self) {
 int side, slot, pair, valid;
 Ov002Slot *p;
 switch(data_ov002_022ce1a8.mode) {
 case 0x80:
  if(self->blocked) return 0;
  if(data_ov002_022cf08c.flags & 1) return 0;
  if(!((data_ov002_022cf08c.flags >> 1)&1)) return 0;
  valid=0;
  if(Ov002_IsTargetStillThere((struct Node *)self,1,0)) {
   pair=Ov002_GetTargetSlot((struct node *)self,1);
   side=(u8)pair; slot=(u8)((u16)pair>>8);
   if(data_ov002_022cf08c.players[side&1].slots[slot].active) valid=1;
  }
  if(!valid) return 0;
  if(Ov002_IsTargetStillThere((struct Node *)self,0,0)) {
   pair=Ov002_GetTargetSlot((struct node *)self,0);
   side=(u8)pair; slot=(u8)((u16)pair>>8);
   if(data_ov002_022cf08c.players[side&1].slots[slot].active && !func_ov002_021c1d64((Card021c1e44 *)self,side,slot)) {
    Ov002_QueueCommand((u16)((side?DUEL_CMD_PLAYER_BIT:0)|DUEL_CMD_SET_ATTACK_USED),(u16)slot,1,0);
    Ov002_QueueSetDuelFlag(1,0);
    return 0x7f;
   }
  }
  return 0;
 case 0x7f: { int side, slot, pair;
  if(gOv002_Battle.otherSlot<5) {
   p=data_ov002_022cf08c.players[gOv002_Battle.other&1].slots;
   if(data_ov002_022cd34c[1-gOv002_Battle.player].copy !=
           p[gOv002_Battle.otherSlot].card.index*2+p[gOv002_Battle.otherSlot].card.player) {
       return 0;
   }
  }
  if(Ov002_IsTargetStillThere((struct Node *)self,1,0)) {
   pair=Ov002_GetTargetSlot((struct node *)self,1);
   side=(u8)pair; slot=(u8)((u16)pair>>8);
   if(data_ov002_022cf08c.players[side&1].slots[slot].active && !func_ov002_021c1d64((Card021c1e44 *)self,side,slot)) {
    if(data_ov002_022cf08c.players[side&1].slots[slot].value) Ov002_TryChangePosition((struct Ov002Self *)self,side,slot,0,0);
    return 0x7e;
   }
  }
  return 0;
 } case 0x7e:
  pair=Ov002_GetTargetSlot((struct node *)self,1);
  side=(u8)pair; slot=(u8)((u16)pair>>8);
  if(!Ov002_PassesAttackRestrictions(side,slot,0)) return 0;
  if(gOv002_Battle.otherSlot>=5) {
   if(!func_ov002_021c023c(side,slot) && !func_ov002_021c026c(side,slot,1)) return 0;
   Ov002_QueueCommand((u16)((side?DUEL_CMD_PLAYER_BIT:0)|DUEL_CMD_ATTACK_DIRECTLY),(u16)slot,1,0);
  } else {
   if(!Ov002_CanAttackMonster(side,slot,gOv002_Battle.other,gOv002_Battle.otherSlot,0)) return 0;
   Ov002_QueueCommand((u16)((side?DUEL_CMD_PLAYER_BIT:0)|DUEL_CMD_ATTACK_MONSTER),(u16)slot,
           (u16)gOv002_Battle.otherSlot,(u16)gOv002_Battle.other);
  }
  return 0x7d;
 case 0x7d:
  Ov002_RequestDamageStep(0); return 0;
 }
 return 0;
}
