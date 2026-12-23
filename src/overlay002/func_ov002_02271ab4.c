struct State {
 unsigned int player:1, pad0:7, card:15, index:9;
 unsigned int pad4;
 unsigned char count;
 char pad9[7];
 unsigned short pairs[3];
 unsigned short active:4, mode:2, pad22:10;
 unsigned int step:8, rest:24;
};
struct Global { char pad[0xd44]; int ready; char pad2[0x28]; int player, slot, extra; };
struct Card { unsigned int low:13, one:1, mid:8, value:8, high:2; char tail[16]; };
struct Row { char pad[0x30]; struct Card cards[5]; char tail[2004]; };
extern struct State data_ov002_022cd300;
extern int data_ov002_022cd744[];
extern struct Global data_ov002_022d016c;
extern struct Row data_ov002_022cf16c[];
extern int func_ov002_021ae484(int x);
extern int func_ov002_021bca00(int self, int id, int player, int slot);
extern int func_ov002_021c38c4(int side, int index);
extern void func_ov002_022592ec(int arg0);
extern int func_ov002_022593f4(void);
extern int func_ov002_02270184(int player, int index, int offset);
extern void func_ov002_02290500(int player, int mode, int (*callback)(int,int,int));
extern int func_ov002_0229ade0(int a, int b, int c, int d);
extern void func_ov002_0229cf10(char *dst, const char *fmt, int val);


int func_ov002_02271ab4(void) {
 switch(data_ov002_022cd300.step) {
 case 0:
  switch(func_ov002_021c38c4(data_ov002_022cd300.player, data_ov002_022cd300.index)) {
  case 0: case 1: case 2: case 3: case 4:
   data_ov002_022cd300.count=0; return 1;
  case 5: case 6:
   if(data_ov002_022cd300.mode==1) { data_ov002_022cd300.count=0; return 1; }
   data_ov002_022cd300.step=10; return 0;
  default:
   if(data_ov002_022cd300.mode==2) { data_ov002_022cd300.count=0; return 1; }
   data_ov002_022cd300.step=20; return 0;
  }
 case 30:
  if(data_ov002_022cd744[data_ov002_022cd300.player]==1) data_ov002_022d016c.ready=1;
  else { char buf3[256]; func_ov002_0229cf10(buf3, (const char *)2, 3); func_ov002_021ae484((int)buf3); }
  data_ov002_022cd300.count=0;
  data_ov002_022cd300.step++; return 0;
 case 31:
  if(data_ov002_022d016c.ready==0) return -1;
  if(data_ov002_022cd744[data_ov002_022cd300.player]==1)
   func_ov002_02290500(data_ov002_022cd300.player,1,func_ov002_02270184);
  else func_ov002_022592ec((int)func_ov002_02270184);
  data_ov002_022cd300.step++; return 0;
 case 32:
  if(func_ov002_022593f4()!=0) {
   int player=data_ov002_022d016c.player;
   int slot=data_ov002_022d016c.slot+data_ov002_022d016c.extra;
   func_ov002_0229ade0(0x28,player,slot,
    data_ov002_022cf16c[player & 1].cards[slot].value*2+
    data_ov002_022cf16c[player & 1].cards[slot].one);
   data_ov002_022cd300.pairs[data_ov002_022cd300.count]=(unsigned char)player|((unsigned char)slot<<8);
   if(++data_ov002_022cd300.count<3) {
    if(func_ov002_021bca00(data_ov002_022cd300.player,data_ov002_022cd300.card,player,slot)!=0) {
     if(data_ov002_022cd744[data_ov002_022cd300.player]==1) data_ov002_022d016c.ready=1;
     else func_ov002_021ae484(0x124);
     data_ov002_022cd300.step++;
    } else data_ov002_022cd300.step--;
    return 0;
   }
   return 1;
  }
  func_ov002_0229ade0(0x29,0,0,0);
  data_ov002_022cd300.step=30; return 0;
 case 33:
  if(data_ov002_022d016c.ready!=0) {
   int count=data_ov002_022cd300.count;
   data_ov002_022cd300.pairs[count]=data_ov002_022cd300.pairs[count-1];
   if(++data_ov002_022cd300.count >= 3) return 1;
  }
  data_ov002_022d016c.ready=1;
  data_ov002_022cd300.step-=2; return 0;
 case 20:
  if(data_ov002_022cd744[data_ov002_022cd300.player]==1) data_ov002_022d016c.ready=1;
  else { char buf2[256]; func_ov002_0229cf10(buf2, (const char *)2, 2); func_ov002_021ae484((int)buf2); }
  data_ov002_022cd300.count=0;
  data_ov002_022cd300.step++; return 0;
 case 21:
  if(data_ov002_022d016c.ready==0) return -1;
  if(data_ov002_022cd744[data_ov002_022cd300.player]==1)
   func_ov002_02290500(data_ov002_022cd300.player,1,func_ov002_02270184);
  else func_ov002_022592ec((int)func_ov002_02270184);
  data_ov002_022cd300.step++; return 0;
 case 22:
  if(func_ov002_022593f4()!=0) {
   int player=data_ov002_022d016c.player;
   int slot=data_ov002_022d016c.slot+data_ov002_022d016c.extra;
   func_ov002_0229ade0(0x28,player,slot,
    data_ov002_022cf16c[player & 1].cards[slot].value*2+
    data_ov002_022cf16c[player & 1].cards[slot].one);
   data_ov002_022cd300.pairs[data_ov002_022cd300.count]=(unsigned char)player|((unsigned char)slot<<8);
   if(++data_ov002_022cd300.count<2) {
    if(func_ov002_021bca00(data_ov002_022cd300.player,data_ov002_022cd300.card,player,slot)!=0) {
     if(data_ov002_022cd744[data_ov002_022cd300.player]==1) data_ov002_022d016c.ready=1;
     else func_ov002_021ae484(0x124);
     data_ov002_022cd300.step++;
    } else data_ov002_022cd300.step--;
    return 0;
   }
   return 1;
  }
  func_ov002_0229ade0(0x29,0,0,0);
  data_ov002_022cd300.step=20; return 0;
 case 23:
  if(data_ov002_022d016c.ready!=0) {
   int count=data_ov002_022cd300.count;
   data_ov002_022cd300.pairs[count]=data_ov002_022cd300.pairs[count-1];
   if(++data_ov002_022cd300.count >= 2) return 1;
  }
  data_ov002_022d016c.ready=1;
  data_ov002_022cd300.step-=2; return 0;
 case 10:
  if(data_ov002_022cd744[data_ov002_022cd300.player]==1) data_ov002_022d016c.ready=1;
  else { func_ov002_021ae484(1); }
  data_ov002_022cd300.step++; return 0;
 case 11:
  if(data_ov002_022d016c.ready==0) return -1;
  if(data_ov002_022cd744[data_ov002_022cd300.player]==1)
   func_ov002_02290500(data_ov002_022cd300.player,1,func_ov002_02270184);
  else func_ov002_022592ec((int)func_ov002_02270184);
  data_ov002_022cd300.step++; return 0;
 case 12:
  if(func_ov002_022593f4()!=0) {
   int player=data_ov002_022d016c.player;
   int slot=data_ov002_022d016c.slot+data_ov002_022d016c.extra;
   func_ov002_0229ade0(0x28,player,slot,
    data_ov002_022cf16c[player & 1].cards[slot].value*2+
    data_ov002_022cf16c[player & 1].cards[slot].one);
   data_ov002_022cd300.count=1;
   data_ov002_022cd300.pairs[0]=(unsigned char)player|((unsigned char)slot<<8);
   return 1;
  }
  func_ov002_0229ade0(0x29,0,0,0);
  data_ov002_022cd300.step=10; return 0;
 }
 return -1;
}
