typedef unsigned short u16;
typedef unsigned char u8;
struct Self { u16 id; u16 side:1, rest:15; u16 pad:2, blocked:1, rest4:13; u16 gap[2]; u16 card, value, count; };
struct Row { unsigned id:13, flag:1, rest:8, value:8, tail:2; char pad[16]; };
typedef struct { unsigned int field0:13, pad13:1, bit14:1, pad15:17; } S021b9ba0;
struct node; struct Node;
struct State { char pad[0x5a8]; int state, count; };
struct Global { char pad[0xd44]; int flag; };
extern struct State data_ov002_022ce1a8;
extern struct Global data_ov002_022d008c;
extern char data_ov002_022cf08c[];
extern int data_ov002_022cdba8[];
extern int data_ov002_022cd664[];
extern u16 func_ov002_0223dda4(struct node *, int);
extern int func_ov002_0223de48(struct Node *, int, int *);
extern int func_ov002_02257564(int, int, int);
extern int func_ov002_021de8e4(int, int, int);
extern int func_ov002_021b9ac0(S021b9ba0 *);
extern int func_ov002_0223b378(int);
extern int func_ov002_022535a4(int, int, int);
extern int func_ov002_0223bbc4(int, int, int *);
extern int func_ov002_021baf88(int);
extern int func_ov002_021bad9c(int, int, int);
extern int func_ov002_021b98d4(int, int);
extern int func_ov002_021c3304(int, int, int);
extern int func_ov002_021ca1d8(int a);
extern int func_ov002_021bc538(int);
extern int func_ov002_021ae3a4(int);
extern void func_ov002_021e2a4c(int);
extern int func_ov002_0227acc8(int side, void *p, int c, int d);
/* The original caller supplies no arguments to this unused-argument function. */
extern void func_ov002_021e2b6c();
int func_ov002_0221cae8(struct Self *self) {
 int lo, hi;
 int raw = func_ov002_0223dda4((struct node *)self, 0);
 lo = (u8)raw;
 hi = (u8)((u16)raw >> 8);
 if (self->blocked) return 0;
 switch (data_ov002_022ce1a8.state) {
 case 0x80: {
  struct Row *row;
  int required;
  if (!func_ov002_0223de48((struct Node *)self,0,0)) return 0;
  if (!func_ov002_02257564((int)self,lo,hi)) return 0;
  row = (struct Row *)(data_ov002_022cf08c + (lo & 1)*0x868 + 0x30);
  self->card = row[hi].id;
  self->value = row[hi].value * 2 + row[hi].flag;
  func_ov002_021de8e4((int)self,lo,hi);
  if (!func_ov002_021b9ac0((S021b9ba0 *)&row[hi])) return 0;
  required = func_ov002_0223b378(self->card);
  self->count = func_ov002_022535a4(self->side,self->id,self->value);
  if (self->count < required) return 0;
  if (!func_ov002_0223bbc4(self->card,self->count,data_ov002_022cdba8)) return 0;
  if (func_ov002_021baf88(0x159d)) {
   if (!func_ov002_021bad9c(self->side,0x158b,-1)) return 0;
  }
  return 0x7f;
 }
 case 0x7f: {
  int i;
  int count = self->count;
  struct Row *p;
  i=0;
  if (count > 0) {
  p = (struct Row *)data_ov002_022cdba8;
  do {
   int slot = func_ov002_021b98d4(self->side,p->value*2+p->flag);
   if (!func_ov002_021c3304(self->side,self->side,slot)) return 0;
   i++;
   p=(struct Row *)((char *)p+4);
  } while (i<count);
  }
  if (!func_ov002_021ca1d8(self->side)) return 0;
  if (func_ov002_021bc538(self->side)<count) return 0;
  if (data_ov002_022cd664[self->side]==1) data_ov002_022d008c.flag=1;
  else func_ov002_021ae3a4(0x59);
  return 0x7d;
 }
 case 0x7d:
  if (!data_ov002_022d008c.flag) return 0;
  data_ov002_022ce1a8.count=0;
  func_ov002_021e2a4c(0);
  return 0x7c;
 case 0x7c: {
  int count=self->count;
  func_ov002_0227acc8(self->side,&data_ov002_022cdba8[data_ov002_022ce1a8.count],1,0);
  data_ov002_022ce1a8.count++;
  return data_ov002_022ce1a8.count<count ? 0x7c : 0x7b;
 }
 case 0x7b: func_ov002_021e2b6c(); return 0;
 default: return 0;
 }
}


