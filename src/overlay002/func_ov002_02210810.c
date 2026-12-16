typedef unsigned short u16;
typedef struct { u16 id; u16 a:1; u16 b:13; u16 c:1; u16 d:1; } S021ff3bc;
struct State { char pad[0x5a8]; int state, count, selected; };
struct Command { char pad[0xd44]; int ready; char pad2[0x30]; int slot; };
struct Player { char pad[0x120]; int cards[0x1d2]; };
extern struct State data_ov002_022ce288;
extern struct Command data_ov002_022d016c;
extern struct Player data_ov002_022cf16c[];
extern int data_ov002_022cd744[];
extern char *func_0202b7ec(int);
extern char *func_0202b830(int);
extern unsigned int func_0202b890(int);
extern void func_ov002_021ae400(int,int);
extern int func_ov002_021ae484(int);
extern int func_ov002_021bc6c4(int);

extern void func_ov002_021e2b3c(int);
extern void func_ov002_021e2c5c(int);
extern int func_ov002_021ff46c(S021ff3bc *, int);
extern int func_ov002_022107b4(int,int,int);
extern void func_ov002_022592ec(int);
extern int func_ov002_022593f4(void);
extern int func_ov002_0227adb8(int,void *,int,int);
extern void func_ov002_02290500(int,int,int (*)(int,int,int));
extern void func_ov002_0229ce5c(char *, const char *, const char *);
int func_ov002_02210810(S021ff3bc *self, int arg1) {
 int player=self->a ^ self->c;
 int count=1;
 char buf[0x100];
 switch (self->id) {
 case 0x12ca: count=2; break;
 case 0x16fd: count=5; break;
 }
 switch(data_ov002_022ce288.state) {
 case 128: { 
  int result;
  data_ov002_022ce288.count=0;
  result=func_ov002_021ff46c(self,arg1);
  if (!result) return 0;
  func_ov002_021e2b3c(result);
  return 127;
 }
 case 127:
  if (!func_ov002_021ff46c(self,arg1)) return 100;
  if (data_ov002_022cd744[self->a]==1) {
   data_ov002_022d016c.ready=1;
  } else if (data_ov002_022ce288.count==0) {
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
   case 0x1a2b: case 0x1a2c: case 0x1a2d: case 0x1a2e: attr=func_0202b890(self->id); break;
   case 0x1a31: type=17; break;
   case 0x1aa1: type=9; break;
   }
   if (type || attr) {
    if (type) func_ov002_0229ce5c(buf,(const char *)0x24,func_0202b7ec(type));
    if (attr) func_ov002_0229ce5c(buf,(const char *)0x24,func_0202b830(attr));
    func_ov002_021ae400(self->a,(int)buf);
   } else func_ov002_021ae400(player,0x11e);
   data_ov002_022d016c.ready=1;
  } else func_ov002_021ae484(0x23);
  return 126;
 case 126:
  if (!data_ov002_022d016c.ready) return 100;
  if (data_ov002_022cd744[player]==1) func_ov002_02290500(player,self->id,func_ov002_022107b4);
  else func_ov002_022592ec((int)func_ov002_022107b4);
  return 125;
 case 125:
  if (func_ov002_022593f4()) {
   int slot=data_ov002_022d016c.slot;
   int special=0;
   int *cards;
   if (self->id==0x165b) special=1;
   data_ov002_022ce288.selected=func_ov002_021bc6c4(player);
   cards=data_ov002_022cf16c[player & 1].cards;
   func_ov002_0227adb8(player,&cards[slot],1,(u16)special|((unsigned)self->id<<16));
   if (++data_ov002_022ce288.count>=count) return 100;
  }
  return 127;
 case 100:
  func_ov002_021e2c5c(data_ov002_022ce288.state);
  return 0;
 }
 return 0;
}
