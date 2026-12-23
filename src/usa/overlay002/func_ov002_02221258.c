typedef unsigned short u16;
struct Self { u16 id; u16 side:1; u16 rest:15; };
struct Card { unsigned id:13; unsigned flag:1; unsigned pad:8; unsigned index:8; unsigned rest:2; };
struct Player { char pad[0x120]; struct Card cards[60]; char tail[0x658]; };
struct Count { unsigned value; char pad[0x864]; };
struct State { char pad[0x5a8]; int state; };
struct Selection { char pad[0xb0]; u16 index; };
extern struct State data_ov002_022ce1a8;
extern struct Player data_ov002_022cf08c[];
extern struct Count data_ov002_022cf098[];
extern struct Selection data_ov002_022d0d8c;
extern int func_ov002_02257a60(void *p, void *q);
extern int func_ov002_021c3afc(int idx);
extern int func_ov002_021e26d0(int self_thing, int arg1);
extern void func_ov002_0226aea4(int arg0, int arg1, int arg2);
extern void func_ov002_021d46ac(u16 a0, u16 a1, u16 a2, u16 a3);
extern void func_ov002_021ae320(int a, int b);
int func_ov002_02221258(struct Self *self, void *q) {
 switch(data_ov002_022ce1a8.state) {
 case 0x80:
  if (func_ov002_02257a60(self,q)==0) return 0;
  if (func_ov002_021c3afc(1-self->side)==0) {
   func_ov002_021e26d0(1-self->side,1);
   return 0x6e;
  }
  func_ov002_0226aea4(self->side,self->id,1);
  return 0x7f;
 case 0x7f: {
  int side=self->side;
  int other=1-side;
  unsigned value=data_ov002_022cf08c[other&1].cards[data_ov002_022d0d8c.index].index*2+
                 data_ov002_022cf08c[other&1].cards[data_ov002_022d0d8c.index].flag;
  unsigned count=data_ov002_022cf098[side&1].value;
  func_ov002_021d46ac(0x3f,(u16)((other&1)|0x16|((value&0x3ff)<<6)),(u16)((side&1)|0x16|((count&0x3ff)<<6)),0);
  return 0;
 }
 case 0x6e:
  func_ov002_021ae320(self->side,0x11);
  return 0x64;
 case 0x64:
  func_ov002_021e26d0(1-self->side,0);
  return 0;
 }
 return 0;
}
