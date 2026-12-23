struct Arg1 { unsigned short f0; unsigned short flags; char pad[20]; };
struct State { char p0[0x484]; int index; char p1[0x14c]; int active; char p2[0xbc]; int step; int special; };
struct Global { char p0[0xd44]; int ready; char p1[8]; int status; int retry; char p2[12]; int choice; char p3[8]; int a; int b; int c; };
extern struct State data_ov002_022ce1a8;
extern struct Global data_ov002_022d008c;
extern void *data_ov002_022cd65c[];
extern int data_ov002_022cd664[];
extern struct Arg1 data_ov002_022ce4a8[];
extern char data_ov002_022cabbc[];
extern int func_0202b0ac(int a0);
extern int func_0202e1e0(int x);
extern int func_ov002_021ae3c0(int x, int y);
extern void func_ov002_021b1378(int arg0,int arg1,int arg2,int arg3);
extern int func_ov002_02245cec(int player,int mode);
extern int func_ov002_02245e30(struct Arg1 *card,int player,int mode);
extern void func_ov002_022460f0(unsigned short *self);
extern void func_ov002_022591d0(int arg);
extern int func_ov002_0228c0c0(void *player,void *arg1);
extern int func_ov002_0228c220(int player,struct Arg1 *arg1);
extern void func_ov002_0229cc78(void *self,unsigned int arg1);
extern void func_ov002_0229cca8(void *self,unsigned int arg1);
extern void func_ov002_0229cd4c(char *dst,const char *fmt,const char *str);
int func_ov002_02246968(void) {
 char buf[0x100];
 struct Arg1 *card;
 void *player = data_ov002_022cd65c[1];
 card = 0;
 int mode;
 if (data_ov002_022ce1a8.special != 0)
  card = &data_ov002_022ce4a8[data_ov002_022ce1a8.index - 1];
 switch (data_ov002_022ce1a8.step) {
 case 0:
  if (data_ov002_022cd664[(int)player] == 1) {
   if (data_ov002_022ce1a8.special != 0) {
    if (func_ov002_02245e30(card,(int)player,1) != 0 && func_ov002_0228c220((int)player,card) != 0) {
     data_ov002_022ce1a8.step = 4;
     return 0;
    }
   } else {
    if (func_ov002_02245cec((int)player,1) != 0 && func_ov002_0228c0c0(player,0) != 0) {
     data_ov002_022ce1a8.step = 4;
     return 0;
    }
   }
   func_ov002_021b1378(0x10,0,0,0);
   return 1;
  }
  data_ov002_022ce1a8.step++;
 case 1: case 5:
  if (data_ov002_022ce1a8.special != 0) {
   if (func_ov002_02245e30(card,(int)player,0) == 0) {
    func_ov002_0229cc78(buf,0xcd);
    func_ov002_0229cca8(buf,(unsigned int)data_ov002_022cabbc);
    func_ov002_0229cca8(buf,0xce);
    mode = 0;
   } else {
    if (func_0202e1e0(card->f0) != 0) {
     func_ov002_0229cd4c(buf,(const char *)7,(const char *)func_0202b0ac(card->f0));
     mode = func_ov002_02245e30(card,(int)player,1) + 1;
    } else {
     func_ov002_0229cd4c(buf,(const char *)8,(const char *)func_0202b0ac(card->f0));
     mode = func_ov002_02245e30(card,(int)player,1) + 1;
    }
   }
  } else {
   if (func_ov002_02245cec((int)player,0) == 0) {
    func_ov002_0229cc78(buf,0xcc);
    func_ov002_0229cca8(buf,(unsigned int)data_ov002_022cabbc);
    func_ov002_0229cca8(buf,0xce);
    mode = 0;
   } else {
    func_ov002_022460f0((unsigned short *)buf);
    mode = func_ov002_02245cec((int)player,1) + 1;
   }
  }
  if (data_ov002_022ce1a8.step == 5) mode = 3;
  func_ov002_021ae3c0((int)buf,mode);
  data_ov002_022ce1a8.step = 2;
  return 0;
 case 2:
  if (data_ov002_022d008c.ready == 0) {
   func_ov002_021b1378(0x10,0,0,0);
   data_ov002_022ce1a8.active = 0;
   return 1;
  }
  data_ov002_022ce1a8.step++;
  data_ov002_022d008c.status = 0;
  return 0;
 case 3:
  if (data_ov002_022ce1a8.special != 0) func_ov002_022591d0(5);
  else func_ov002_022591d0(4);
  data_ov002_022ce1a8.step++;
  return 0;
 case 4:
  if (data_ov002_022d008c.status == 0) {
   data_ov002_022ce1a8.step = 5;
   return 0;
  }
  if (data_ov002_022d008c.choice != 3) {
   data_ov002_022d008c.retry = 1;
   data_ov002_022ce1a8.step--;
   return 0;
  }
  data_ov002_022d008c.status = 0;
  data_ov002_022ce1a8.step = 10;
  return 0;
 case 10:
  if (data_ov002_022ce1a8.special != 0)
   func_ov002_021b1378(0x11,(unsigned short)data_ov002_022d008c.a,(unsigned short)data_ov002_022d008c.b,(unsigned short)data_ov002_022d008c.c);
  else
   func_ov002_021b1378(0xe,(unsigned short)data_ov002_022d008c.a,(unsigned short)data_ov002_022d008c.b,(unsigned short)data_ov002_022d008c.c);
  return 1;
 }
 return 1;
}

