typedef unsigned int u32;
typedef unsigned short u16;
struct Result { int mode, result, source, target, a, b, damageA, damageB; };
struct Damage { int amount, pad[2], player, rest; };
struct State { int player, opponent, mode; int pad[4]; int source, target; char gap[120]; struct Damage damage[2]; char rest[108]; };
struct Value { int value; char pad[40]; };
struct ShortSlot { u16 value; char pad[18]; };
struct WordSlot { u32 value; char pad[16]; };
struct SideWord { struct WordSlot slot[5]; char tail[2052]; };
struct SideShort { struct ShortSlot slot[5]; char tail[2052]; };
struct PlayerValue { int value; char pad[2148]; };
extern struct State data_ov002_022cd314;
extern char data_ov002_022cd36c[], data_ov002_022cd370[];
extern struct Value data_ov002_022cd468[][5], data_ov002_022cd46c[][5], data_ov002_022cd470[][5];
extern struct SideWord data_ov002_022cf0cc[];
extern struct SideShort data_ov002_022cf0c2[], data_ov002_022cf0c4[];
extern struct PlayerValue data_ov002_022cf08c[];
extern void func_ov002_021aa478(int, int);
extern void func_ov002_021ab980(int, int);
/* The matched callee is declared void, but this original caller consumes r0. */
extern int func_ov002_021b2fcc(int arg0, int arg1, int arg2);
extern int func_ov002_021b3dec(int arg0, int arg1, int arg2);
/* The original passes only r0 and r1 to this four-parameter thunk. */
extern int func_ov002_021b9dd8();
extern int func_ov002_021b9dec(int player, int idx);
extern int func_ov002_021bad9c(int player, int id, int except);
extern int func_ov002_021baf88(int id);
extern int func_ov002_021bc14c(u32 side, u32 id);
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
  bits = data_ov002_022cf0cc[player & 1].slot[source].value;
  value=data_ov002_022cf0c4[player & 1].slot[source].value;
  if ((value & ~((bits >> 6)&1)) & ~(((bits >> 1)|(bits >> 2))&1)) {
   if (func_ov002_022837f8(player,source,target)) {
    out->result=1;
    out->b=1;
    return;
   }
  }
 }
 save = data_ov002_022cd314;
 data_ov002_022cd314.mode=out->mode;
 data_ov002_022cd314.player=player;
 data_ov002_022cd314.source=source;
 data_ov002_022cd314.opponent=(1-player);
 special=0;
 data_ov002_022cd314.target=target;
 func_ov002_021aa478(0,1);
 i=func_ov002_021bad9c((1-player),0x1381,-1);
 if (i) {
  do {
   *(int *)((char *)&data_ov002_022cd314 + player*0x38+0x48) /= 2;
  } while (--i);
 }
 func_ov002_021ab980(0,1);
 for (int j=0;j<2;++j) {
  if (player==data_ov002_022cd314.damage[j].player) out->damageA += data_ov002_022cd314.damage[j].amount;
  else out->damageB += data_ov002_022cd314.damage[j].amount;
 }
 if (out->mode) out->result=1;
 else {
  if (!((data_ov002_022cf0cc[player & 1].slot[source].value >>6)&1)) {
   switch (func_ov002_021b9dec(player,source)) {
   case 0x10a6: out->b=1; out->a=1; break;
   case 0x1657: case 0x172c: if (out->a) out->b=1; break;
   case 0x13cb:
    if (!data_ov002_022cf0c2[(1-player) & 1].slot[target].value && func_ov002_021bc14c(player,0)>1) out->damageB+=500;
    break;
   case 0x16bf: special=1; break;
   }
  }
  bits=data_ov002_022cf0cc[(1-player) & 1].slot[target].value;
  value=data_ov002_022cf0c4[(1-player) & 1].slot[target].value;
  if ((value & ~((bits>>6)&1)) & ~(((bits>>1)|(bits>>2))&1)) {
   switch (func_ov002_021b9dec((1-player),target)) {
   case 0x10a6: case 0x1657: out->b=1; out->a=1; break;
   case 0x172c: if (out->b) out->a=1; break;
   case 0x129a:
    if (!data_ov002_022cf0c2[(1-player) & 1].slot[target].value) {
     out->damageA += data_ov002_022cd46c[player][source].value;
     out->b=1;
    }
    break;
   }
  }
  if (func_ov002_021b3dec(player,11,0x1669)) special=1;
  if (func_ov002_021b3dec(player,11,0x14a6)) special=1;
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
  if (!out->a && !out->b && !func_ov002_021baf88(0x166c)) {
   if (func_ov002_021b2fcc(player,source,0x143a)) {
    if (func_ov002_021b9dd8((1-player),target)) out->result=1;
   }
   switch (func_ov002_021b9dec((1-player),target)) {
   case 0x129c:
    if (func_ov002_02283ab8(player,source,1)>=1000 && data_ov002_022cf08c[player&1].value>1000 && out->damageA<=1000) out->result=1;
    break;
   case 0x152e:
    if (!data_ov002_022cf0c4[(1-player)&1].slot[target].value && data_ov002_022cf08c[player&1].value>1000 && out->damageA<=1000) out->result=1;
    break;
   }
  }
  if (data_ov002_022cf08c[player&1].value<=out->damageA) out->result=0;
  if (flag && special) out->result=1;
 }
 data_ov002_022cd314=save;
}
