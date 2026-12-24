#include "../game/ov002_duel.h"

struct Result { int mode, result, source, target, a, b, damageA, damageB; };
struct Damage { int amount, pad[2], player, rest; };
struct State { int player, opponent, mode; int pad[4]; int source, target; char gap[120]; struct Damage damage[2]; char rest[108]; };
struct Value { int value; char pad[40]; };
extern struct State gOv002_Battle;
extern char data_ov002_022cd36c[], data_ov002_022cd370[];
extern struct Value data_ov002_022cd468[][5], data_ov002_022cd46c[][5], data_ov002_022cd470[][5];

extern void func_ov002_021aa478(int, int);
extern void func_ov002_021ab980(int, int);
extern int func_ov002_021b2fcc(int arg0, int arg1, int arg2);
extern int Ov002_SlotHasEffect(int arg0, int arg1, int arg2);
extern int Ov002_CountCounters1439(int, int);
extern int Ov002_GetSlotCardId(int player, int idx);
extern int Ov002_CountActiveCardsOf(int player, int id, int except);
extern int Ov002_CountActiveCards(int id);
extern int Ov002_CountMonstersByPosition(u32 side, u32 id);
extern int func_ov002_022837f8(int player, int source, int target);
extern int func_ov002_02283ab8(int player, int arg1, int arg2);
void func_ov002_02283b60(int player, int source, int target, int flag, struct Result *out) {
 struct State save;
 int special;
 int i;
 u32 bits, value;
 out->mode = target >= 5;
 out->source = source;
 out->target = target;
 out->damageA = 0;
 out->damageB = 0;
 out->a = 0;
 out->b = 0;
 if (!out->mode) {
  bits = data_ov002_022cf08c.players[player & 1].slots[source].flags;
  value=data_ov002_022cf08c.players[player & 1].slots[source].active;
  if ((value & ~((bits >> 6)&1)) & ~(((bits >> 1)|(bits >> 2))&1)) {
   if (func_ov002_022837f8(player,source,target)) {
    out->result=1;
    out->b=1;
    return;
   }
  }
 }
 save = gOv002_Battle;
 gOv002_Battle.mode=out->mode;
 gOv002_Battle.player=player;
 gOv002_Battle.source=source;
 gOv002_Battle.opponent=(1-player);
 special=0;
 gOv002_Battle.target=target;
 func_ov002_021aa478(0,1);
 i=Ov002_CountActiveCardsOf((1-player),0x1381,-1);
 if (i) {
  do {
   *(int *)((char *)&gOv002_Battle + player*0x38+0x48) /= 2;
  } while (--i);
 }
 func_ov002_021ab980(0,1);
 for (int j=0;j<2;++j) {
  if (player==gOv002_Battle.damage[j].player) out->damageA += gOv002_Battle.damage[j].amount;
  else out->damageB += gOv002_Battle.damage[j].amount;
 }
 if (out->mode) out->result=1;
 else {
  if (!((data_ov002_022cf08c.players[player & 1].slots[source].flags >>6)&1)) {
   switch (Ov002_GetSlotCardId(player,source)) {
   case 0x10a6: out->b=1; out->a=1; break;
   case 0x1657: case 0x172c: if (out->a) out->b=1; break;
   case 0x13cb:
    if (!data_ov002_022cf08c.players[(1-player) & 1].slots[target].value && Ov002_CountMonstersByPosition(player,0)>1) out->damageB+=500;
    break;
   case 0x16bf: special=1; break;
   }
  }
  bits=data_ov002_022cf08c.players[(1-player) & 1].slots[target].flags;
  value=data_ov002_022cf08c.players[(1-player) & 1].slots[target].active;
  if ((value & ~((bits>>6)&1)) & ~(((bits>>1)|(bits>>2))&1)) {
   switch (Ov002_GetSlotCardId((1-player),target)) {
   case 0x10a6: case 0x1657: out->b=1; out->a=1; break;
   case 0x172c: if (out->b) out->a=1; break;
   case 0x129a:
    if (!data_ov002_022cf08c.players[(1-player) & 1].slots[target].value) {
     out->damageA += data_ov002_022cd46c[player][source].value;
     out->b=1;
    }
    break;
   }
  }
  if (Ov002_SlotHasEffect(player,11,0x1669)) special=1;
  if (Ov002_SlotHasEffect(player,11,0x14a6)) special=1;
  out->a |= *(int *)(data_ov002_022cd36c+player*0x38) | *(int *)(data_ov002_022cd370+player*0x38);
  out->b |= *(int *)(data_ov002_022cd36c+(1-player)*0x38) | *(int *)(data_ov002_022cd370+(1-player)*0x38);
  out->result=out->damageB>0 || out->b>out->a;
  if (out->b && out->a) {
   if (data_ov002_022cd46c[player][source].value>data_ov002_022cd470[player][source].value) {
    i=data_ov002_022cd468[player][source].value;
    if (i<=4 || i<=data_ov002_022cd468[(1-player)][target].value) {
     int max=func_ov002_02283ab8(player,source,1);
     if (max<=data_ov002_022cd46c[player][source].value && max>=1600) {
      if (max>func_ov002_02283ab8((1-player),target,1)) out->result=1;
     }
    }
   }
  }
  if (!out->a && !out->b && !Ov002_CountActiveCards(0x166c)) {
   if (func_ov002_021b2fcc(player,source,0x143a)) {
    if (Ov002_CountCounters1439((1-player),target)) out->result=1;
   }
   switch (Ov002_GetSlotCardId((1-player),target)) {
   case 0x129c:
    if (func_ov002_02283ab8(player,source,1)>=1000 && data_ov002_022cf08c.players[player&1].lifePoints>1000 && out->damageA<=1000) out->result=1;
    break;
   case 0x152e:
    if (!data_ov002_022cf08c.players[(1-player)&1].slots[target].active && data_ov002_022cf08c.players[player&1].lifePoints>1000 && out->damageA<=1000) out->result=1;
    break;
   }
  }
  if (data_ov002_022cf08c.players[player&1].lifePoints<=out->damageA) out->result=0;
  if (flag && special) out->result=1;
 }
 gOv002_Battle=save;
}
