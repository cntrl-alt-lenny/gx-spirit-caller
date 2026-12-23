typedef unsigned short u16;
typedef struct { u16 id; u16 a:1; u16 b:13; u16 c:1; u16 d:1; } S021ff3bc;
struct State { char pad[0x5a8]; int state, count, selected; };
struct Command { char pad[0xd44]; int ready; char pad2[0x30]; int slot; };
struct Player { char pad[0x120]; int cards[0x1d2]; };
extern struct State data_ov002_022ce1a8;
extern struct Command data_ov002_022d008c;
extern struct Player data_ov002_022cf08c[];
extern int data_ov002_022cd664[];
extern char *func_0202b798(int);
extern char *func_0202b7dc(int);
extern unsigned int func_0202b83c(int);
extern void func_ov002_021ae320(int,int);
extern int func_ov002_021ae3a4(int);
extern int func_ov002_021bc5e4(int);

extern void func_ov002_021e2a4c(int);
extern void func_ov002_021e2b6c(int);
extern int func_ov002_021ff37c(S021ff3bc *, int);
extern int func_ov002_022106c4(int,int,int);
extern void func_ov002_02259204(int);
extern int func_ov002_0225930c(void);
extern int func_ov002_0227acc8(int,void *,int,int);
extern void func_ov002_022903f0(int,int,int (*)(int,int,int));
extern void func_ov002_0229cd4c(char *, const char *, const char *);
int func_ov002_02210720(S021ff3bc *self, int arg1) {
 int player=self->a ^ self->c;
 int count=1;
 char buf[0x100];
 switch (self->id) {
 case 0x12ca: count=2; break;
 case 0x16fd: count=5; break;
 }
 switch(data_ov002_022ce1a8.state) {
 case 128: { 
  int result;
  data_ov002_022ce1a8.count=0;
  result=func_ov002_021ff37c(self,arg1);
  if (!result) return 0;
  func_ov002_021e2a4c(result);
  return 127;
 }
 case 127:
  if (!func_ov002_021ff37c(self,arg1)) return 100;
  if (data_ov002_022cd664[self->a]==1) {
   data_ov002_022d008c.ready=1;
  } else if (data_ov002_022ce1a8.count==0) {
   int type=0;
   int attr=0;
   switch(self->id) {
   case 0x12a4: type=10; break;
   case 0x12ca: type=1; break;
   case 0x153b: type=2; break;
   case 0x1572: attr=2; break;
   case 0x16f6: type=4; break;
   case 0x1715: type=9; break;
   case 0x1879: type=1; break;
   case 0x19ac: type=7; break;
   case 0x1a2b: case 0x1a2c: case 0x1a2d: case 0x1a2e: attr=func_0202b83c(self->id); break;
   case 0x1a31: type=17; break;
   case 0x1aa1: type=9; break;
   }
   if (type || attr) {
    if (type) func_ov002_0229cd4c(buf,(const char *)0x24,func_0202b798(type));
    if (attr) func_ov002_0229cd4c(buf,(const char *)0x24,func_0202b7dc(attr));
    func_ov002_021ae320(self->a,(int)buf);
   } else func_ov002_021ae320(player,0x11e);
   data_ov002_022d008c.ready=1;
  } else func_ov002_021ae3a4(0x23);
  return 126;
 case 126:
  if (!data_ov002_022d008c.ready) return 100;
  if (data_ov002_022cd664[player]==1) func_ov002_022903f0(player,self->id,func_ov002_022106c4);
  else func_ov002_02259204((int)func_ov002_022106c4);
  return 125;
 case 125:
  if (func_ov002_0225930c()) {
   int slot=data_ov002_022d008c.slot;
   int special=0;
   int *cards;
   if (self->id==0x165b) special=1;
   data_ov002_022ce1a8.selected=func_ov002_021bc5e4(player);
   cards=data_ov002_022cf08c[player & 1].cards;
   func_ov002_0227acc8(player,&cards[slot],1,(u16)special|((unsigned)self->id<<16));
   if (++data_ov002_022ce1a8.count>=count) return 100;
  }
  return 127;
 case 100:
  func_ov002_021e2b6c(data_ov002_022ce1a8.state);
  return 0;
 }
 return 0;
}
