typedef unsigned short u16;
typedef struct { u16 f0,f2,f4,f6; char pad[0x804]; int active,state; unsigned int timer; } State;
typedef struct { int life; char pad[0x864]; } Player;
extern State data_ov002_022ce870;
extern Player data_ov002_022cf08c[];
extern char data_ov002_022cf0b4[][0x868];
extern struct { int a,b,c; } data_ov002_022cd314;
extern struct { int a,player; } data_ov002_022cd65c;
extern struct { char pad[0xcec]; int player; char pad2[0x18]; int card; } data_ov002_022d008c;
extern int func_0202e2bc(int unused0);
extern int func_ov002_021b0a2c(int arg0);
extern void func_ov002_021b0a74(int id,int value);
extern int func_ov002_021b0afc(void *self,int arg);
extern int func_ov002_021b0b24(int self,int arg1);
extern void func_ov002_021b1e40(int,int,int,int,int);
extern int func_ov002_0229acd0(int,int,int,int);
extern int func_ov002_0229c6e8(int arg);
void func_ov002_021d3fc0(int arg) {
 int offset,side;
 char *base;
 int kind,card,delta;
 side = (data_ov002_022ce870.f0 & 0x8000) ? 1:0;
 if(arg) delta=data_ov002_022ce870.f2; else delta=-data_ov002_022ce870.f2;
 kind=data_ov002_022ce870.f4;
 card=data_ov002_022ce870.f6;
 switch(data_ov002_022ce870.state) {
 case 0: {

  func_ov002_0229acd0(14,side,delta,(u16)(((unsigned char)kind<<8)|1));
  offset=(side&1)*0x868;
  base=(char *)data_ov002_022cf08c;
  if(*(int *)(base+offset)>0 && *(int *)(base+offset)<=-delta) {
   data_ov002_022d008c.card=card;
   switch(card) {
   case 0x16ec: case 0x1725: case 0x1729: case 0x1985: case 0x1986: case 0x1b2e: case 0x1b2f:
    if(data_ov002_022cd314.c) *(int *)data_ov002_022cf0b4[(1-side)&1]=card;
    break;
   }
  }
  if(side==(data_ov002_022cd65c.player^1) && delta<0) {
   if(kind==1) {
    int amount=-delta;
    func_ov002_021b0afc(3,amount);
    func_ov002_021b0b24(4,amount);
    func_ov002_021b0b24(10,amount);
    func_ov002_021b0afc(9,func_ov002_021b0a2c(10));
    if(data_ov002_022cd314.c) {
     func_ov002_021b0b24(7,amount);
     if(func_0202e2bc(card)) func_ov002_021b0b24(11,amount);
    }
    if(data_ov002_022d008c.player==(data_ov002_022cd65c.player^1)) {
     func_ov002_021b0afc(5,amount);
     func_ov002_021b0b24(6,amount);
    }
    if(*(int *)(base+offset)>0 && *(int *)(base+offset)<=amount && side==(data_ov002_022cd65c.player^1)) func_ov002_021b0a74(8,amount);
   } else if(kind==0) {
    int amount=-delta;
    func_ov002_021b0afc(1,amount);
    func_ov002_021b0b24(2,amount);
    func_ov002_021b0b24(10,amount);
    func_ov002_021b0afc(9,func_ov002_021b0a2c(10));
    if(*(int *)(base+offset)>0 && *(int *)(base+offset)<=amount && side==(data_ov002_022cd65c.player^1)) func_ov002_021b0a74(8,amount);
   }
   func_ov002_021b0a74(55,-delta==*(int *)(base+offset));
  }
  if(side==data_ov002_022cd65c.player && delta<0) func_ov002_021b0a74(54,1);
  if(side==data_ov002_022cd65c.player && delta>0) func_ov002_021b0b24(18,delta);
  data_ov002_022ce870.state++;
  break;
 }
 case 1:
  if(func_ov002_0229c6e8(14)) return;
  func_ov002_0229acd0(73,side,delta,kind);
  data_ov002_022ce870.state++;
  data_ov002_022ce870.timer=0;
  break;
 case 2:
  if(func_ov002_0229c6e8(73)) return;
  if(++data_ov002_022ce870.timer>10) data_ov002_022ce870.state++;
  break;
 case 3:
  func_ov002_0229acd0(14,side,delta,(u16)((unsigned char)kind<<8));
  data_ov002_022ce870.state++;
  break;
 case 4:
  if(func_ov002_0229c6e8(14)) return;
  if(delta<0) {
   int life=data_ov002_022cf08c[side&1].life;
   life+=delta;
   if(life<0) life=0;
   data_ov002_022cf08c[side&1].life=life;
  } else if(data_ov002_022cf08c[side&1].life!=0) data_ov002_022cf08c[side&1].life+=delta;
  if(kind==2 && side==data_ov002_022d008c.player) func_ov002_021b1e40(side,11,33,0x14c0,-delta);
  func_ov002_021b0afc(19,data_ov002_022cf08c[data_ov002_022cd65c.player&1].life);
  func_ov002_021b0afc(20,data_ov002_022cf08c[(data_ov002_022cd65c.player^1)&1].life-data_ov002_022cf08c[data_ov002_022cd65c.player&1].life);
  func_ov002_0229acd0(8,0,0,0);
  data_ov002_022ce870.active=0;
  break;
 }
}





