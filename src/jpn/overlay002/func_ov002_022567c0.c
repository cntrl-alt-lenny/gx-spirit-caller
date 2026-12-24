#include "../game/ov002_duel.h"

struct Pair { int first, second; };
struct Pairs { struct Pair v[2]; };
struct Word { u32 index:9; u32 side:1; u32 pad:5; u32 active:1; u32 rest:16; };
extern const struct Pairs data_ov002_022be050;
struct State {
 u8 pad[0x5d4];
 u32 count;
 u32 unknown;
 u8 types[32];
 int args[32];
};
extern struct State data_ov002_022ce1a8;
extern struct Word data_ov002_022ce7a4[];

extern int Ov002_FindCopyByCardId(int a, u32 b);
extern int Ov002_FindInDeckById(int player, int arg1);
extern int Ov002_FindInHandById(int player, int arg1);
extern int func_ov002_021e2fc4(int arg0, int arg1, int arg2);
extern u32 func_ov002_02253660(u32 x, u32 y, u32 z);
int func_ov002_022567c0(void) {
 struct Pairs pairs = data_ov002_022be050;
 u32 i;
 int side;
 for (i=0; i<data_ov002_022ce1a8.count; i++) {
  if (data_ov002_022ce1a8.types[i] == 0x1b && data_ov002_022ce7a4[i].active) {
   u32 id = data_ov002_022cf08c.records[data_ov002_022ce7a4[i].index].id;
   switch (id) {
   case 0x17c7: pairs.v[data_ov002_022ce7a4[i].side].first = i; break;
   case 0x17c8: pairs.v[data_ov002_022ce7a4[i].side].second = i; break;
   }
  }
 }
 for (side=0; side<2; side++) {
  if (pairs.v[side].first>=0 && pairs.v[side].second>=0) {
   if (Ov002_FindInHandById(side,0x17c9)>=0 || Ov002_FindInDeckById(side,0x17c9)>=0) {
    if (func_ov002_02253660(side,0x10,Ov002_FindCopyByCardId(side,0x17c9))==0) {
     if (func_ov002_021e2fc4((((u32)side<<31)&0x80000000) | (((u32)data_ov002_022ce1a8.types[pairs.v[side].first]<<25)&0x7e000000) | 0x5017c9,0,data_ov002_022ce1a8.args[pairs.v[side].first])) return 1;
    }
   }
  }
 }
 return 0;
}
