typedef unsigned short u16;
typedef unsigned int u32;
struct Ov002Self { u16 a; u16 b0:1; u16 pad:15; };
struct State { char pad[0x5a8]; int state; int choice; };
struct Globals { char pad[0xcf8]; int flag; char pad2[0x48]; int choice; };
extern struct State data_ov002_022ce1a8;
extern struct Globals data_ov002_022d008c;
extern char data_ov002_022cf098[], data_ov002_022cf09c[];
extern int data_ov002_022cd664[];
extern int func_ov002_021e95b0(struct Ov002Self *self, int player, int idx);
extern int func_ov002_021eb7d8(struct Ov002Self *self, int player, int idx);
extern int func_ov002_02257790(void *self, int (*fn)());
extern int func_ov002_021e0f5c();
extern u32 func_ov002_02257668(void *ctx, int (*cb)(void *, int, int));
extern int func_ov002_021bad9c(int player, int id, int except);
extern int func_ov002_021de318(int a, int b);
extern void func_ov002_0226ae48(int arg0, int arg1, int arg2);
extern void func_ov002_0226afe0(int arg0, int arg1, int arg2);
extern int func_ov002_021f4170(int id, int index);
extern int func_ov002_021ae434(int id, int a, int b, int c, int d, int mask);
int func_ov002_022306d8(struct Ov002Self *self) {
 int mask, side, i;
 int a,b,c,d;
 switch (data_ov002_022ce1a8.state) {
 case 0x80:
  mask=0;
  if (func_ov002_02257790(self, func_ov002_021e95b0)) mask |= 1;
  if (func_ov002_02257790(self, func_ov002_021eb7d8)) mask |= 2;
  side=self->b0;
  if (*(int *)(data_ov002_022cf098 + ((1-side)&1)*0x868)) mask |= 4;
  if (*(u32 *)(data_ov002_022cf09c + (side&1)*0x868) >= 2) {
   if (data_ov002_022d008c.flag == 0 || func_ov002_021bad9c(1-side,0x178b,-1)==0) mask |= 8;
  }
  if (!mask) return 0;
  if (data_ov002_022cd664[self->b0] == 1) {
   for(i=0;i<4;i++) if (mask & (1<<i)) break;
   data_ov002_022d008c.choice=i;
  } else {
   a=func_ov002_021f4170(self->a,0);
   b=func_ov002_021f4170(self->a,1);
   c=func_ov002_021f4170(self->a,2);
   d=func_ov002_021f4170(self->a,3);
   func_ov002_021ae434(0x103,a,b,c,d,mask);
  }
  return 0x7f;
 case 0x7f:
  data_ov002_022ce1a8.choice=data_ov002_022d008c.choice;
  func_ov002_0226afe0(1-self->b0,self->a,data_ov002_022d008c.choice);
  return 0x7e;
 case 0x7e:
  switch(data_ov002_022ce1a8.choice) {
  case 0: func_ov002_021de318((int)self,func_ov002_02257668(self,(int (*)(void *,int,int))func_ov002_021e95b0)); break;
  case 1: func_ov002_021de318((int)self,func_ov002_02257668(self,(int (*)(void *,int,int))func_ov002_021eb7d8)); break;
  case 2: func_ov002_0226ae48(1-self->b0,1,2); break;
  case 3: func_ov002_021e0f5c(self->b0,2); break;
  }
  return 0;
 }
 return 0;
}
