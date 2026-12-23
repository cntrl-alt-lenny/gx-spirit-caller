#include "../game/ov002_selection.h"

struct Node {
 unsigned short id;
 unsigned short side:1; unsigned short index:5; unsigned short :10;
 unsigned short :2; unsigned short blocked:1; unsigned short :3; unsigned short key:9; unsigned short :1;
 unsigned short pad[3]; unsigned short enabled;
};
struct Key { u32 id:13; u32 flag:1; u32 :8; u32 kind:8; u32 :2; };
struct Slot { char pad0[12]; u32 count; char pad[32]; struct { struct Key key; char pad[16]; } entries[12]; struct Key keys[466]; };
struct Count { u32 count; char pad[0x864]; };
struct State { char pad[0x5a8]; int state; };
struct Choice { char pad[0xd0]; u32 flags; char pad2[0xc7c]; int active; char pad3[16]; int mode; };
extern struct Slot data_ov002_022cf08c[];
extern struct Count data_ov002_022cf098[];
extern struct Choice data_ov002_022d008c;
extern struct State data_ov002_022ce1a8;
extern int data_ov002_022cd664[];
extern void func_ov002_021ae320(int a, int b);
extern void func_ov002_021e267c(int player, int a, int b, int c);
extern int func_ov002_021e26d0(int self_thing, int arg1);
extern void func_ov002_022591d0(int arg);
extern void func_ov002_0226afa4(int arg0, int arg1);
extern int func_ov002_0226ea58(int a, int b);
extern int func_ov002_02271988(int arg0, int arg1, int arg2);
extern void func_ov002_02290b8c(int side);
int func_ov002_0221662c(struct Node *self) {
 unsigned side;
 unsigned key;
 if (self->blocked) return 0;
 side = self->side;
 key = self->key;
 if (key != data_ov002_022cf08c[side & 1].entries[self->index].key.kind * 2 + data_ov002_022cf08c[side & 1].entries[self->index].key.flag) return 0;
 if (data_ov002_022d008c.flags & 1) return 0;
 if (self->enabled == 0) return 0;
 switch(data_ov002_022ce1a8.state) {
 case 0x80: {
 unsigned i, count=0;
 unsigned limit = data_ov002_022cf098[side & 1].count;
 for (i=0; i < limit; i++) {
 if (func_ov002_0226ea58(self->side, data_ov002_022cf08c[self->side & 1].keys[i].kind * 2 + data_ov002_022cf08c[self->side & 1].keys[i].flag)) count++;
 limit = data_ov002_022cf08c[self->side & 1].count;
 }
 if(count == 0) return 0x78;
 func_ov002_021ae320(self->side,0x27);
 return 0x7f;
 }
 case 0x7f:
 data_ov002_022cd220.option=0;
 side=self->side;
 if(data_ov002_022cd664[side] == 1) func_ov002_02290b8c(side);
 else func_ov002_022591d0(6);
 return 0x7e;
 case 0x7e:
 if(data_ov002_022d008c.active == 0) return 0x80;
 if(data_ov002_022d008c.mode != 4 && data_ov002_022d008c.mode != 6) return 0x7f;
 func_ov002_02271988(data_ov002_022d008c.mode == 4 ? 1 : 0,0,0);
 return 0x7d;
 case 0x7d:
 if(data_ov002_022cd220.flag3) return 0x7f;
 func_ov002_021e267c(side,self->id,1,0);
 return 0;
 case 0x78:
 func_ov002_021e26d0(side,1);
 func_ov002_0226afa4(1-self->side,self->id);
 return 0x77;
 case 0x77:
 func_ov002_021e26d0(side,0);
 return 0;
 }
 return 0;
}







