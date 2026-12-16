typedef unsigned short u16;
struct Self { u16 id; u16 side:1; u16 rest:15; };
struct Card { unsigned id:13; unsigned flag:1; unsigned pad:8; unsigned index:8; unsigned rest:2; };
struct Player { char pad[0x120]; struct Card cards[60]; char tail[0x658]; };
struct Count { unsigned value; char pad[0x864]; };
struct State { char pad[0x5a8]; int state; };
struct Selection { char pad[0xb0]; u16 index; };
extern struct State data_ov002_022ce288;
extern struct Player data_ov002_022cf16c[];
extern struct Count data_ov002_022cf178[];
extern struct Selection data_ov002_022d0e6c;
extern int func_ov002_02257b48(void *p, void *q);
extern int func_ov002_021c3bdc(int idx);
extern int func_ov002_021e27c0(int self_thing, int arg1);
extern void func_ov002_0226af94(int arg0, int arg1, int arg2);
extern void func_ov002_021d479c(u16 a0, u16 a1, u16 a2, u16 a3);
extern void func_ov002_021ae400(int a, int b);
int func_ov002_02221348(struct Self *self, void *q) {
 switch(data_ov002_022ce288.state) {
 case 0x80:
  if (func_ov002_02257b48(self,q)==0) return 0;
  if (func_ov002_021c3bdc(1-self->side)==0) {
   func_ov002_021e27c0(1-self->side,1);
   return 0x6e;
  }
  func_ov002_0226af94(self->side,self->id,1);
  return 0x7f;
 case 0x7f: {
  int side=self->side;
  int other=1-side;
  unsigned value=data_ov002_022cf16c[other&1].cards[data_ov002_022d0e6c.index].index*2+
                 data_ov002_022cf16c[other&1].cards[data_ov002_022d0e6c.index].flag;
  unsigned count=data_ov002_022cf178[side&1].value;
  func_ov002_021d479c(0x3f,(u16)((other&1)|0x16|((value&0x3ff)<<6)),(u16)((side&1)|0x16|((count&0x3ff)<<6)),0);
  return 0;
 }
 case 0x6e:
  func_ov002_021ae400(self->side,0x11);
  return 0x64;
 case 0x64:
  func_ov002_021e27c0(1-self->side,0);
  return 0;
 }
 return 0;
}
