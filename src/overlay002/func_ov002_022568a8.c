typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;
struct Pair { int first, second; };
struct Pairs { struct Pair v[2]; };
struct Word { u32 index:9; u32 side:1; u32 pad:5; u32 active:1; u32 rest:16; };
struct Ent { u16 id:13; u16 rest:3; u16 pad; };
extern const struct Pairs data_ov002_022be160;
struct State {
 u8 pad[0x5d4];
 u32 count;
 u32 unknown;
 u8 types[32];
 int args[32];
};
extern struct State data_ov002_022ce288;
extern struct Word data_ov002_022ce884[];
extern struct Ent data_ov002_022d0250[];
extern int func_ov002_021b97d4(int a, u32 b);
extern int func_ov002_021ba294(int player, int arg1);
extern int func_ov002_021c3b60(int player, int arg1);
extern int func_ov002_021e30b4(int arg0, int arg1, int arg2);
extern u32 func_ov002_02253748(u32 x, u32 y, u32 z);
int func_ov002_022568a8(void) {
 struct Pairs pairs = data_ov002_022be160;
 u32 i;
 int side;
 for (i=0; i<data_ov002_022ce288.count; i++) {
  if (data_ov002_022ce288.types[i] == 0x1b && data_ov002_022ce884[i].active) {
   u32 id = data_ov002_022d0250[data_ov002_022ce884[i].index].id;
   switch (id) {
   case 0x17c7: pairs.v[data_ov002_022ce884[i].side].first = i; break;
   case 0x17c8: pairs.v[data_ov002_022ce884[i].side].second = i; break;
   }
  }
 }
 for (side=0; side<2; side++) {
  if (pairs.v[side].first>=0 && pairs.v[side].second>=0) {
   if (func_ov002_021c3b60(side,0x17c9)>=0 || func_ov002_021ba294(side,0x17c9)>=0) {
    if (func_ov002_02253748(side,0x10,func_ov002_021b97d4(side,0x17c9))==0) {
     if (func_ov002_021e30b4((((u32)side<<31)&0x80000000) | (((u32)data_ov002_022ce288.types[pairs.v[side].first]<<25)&0x7e000000) | 0x5017c9,0,data_ov002_022ce288.args[pairs.v[side].first])) return 1;
    }
   }
  }
 }
 return 0;
}
