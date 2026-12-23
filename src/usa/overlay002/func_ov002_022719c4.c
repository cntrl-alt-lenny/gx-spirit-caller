#include "../game/ov002_duel.h"
#include "../game/ov002_selection.h"

extern int data_ov002_022cd664[];


extern int func_ov002_021ae3a4(int x);
extern int func_ov002_021bc920(int self, int id, int player, int slot);
extern int func_ov002_021c37e4(int side, int index);
extern void func_ov002_02259204(int arg0);
extern int func_ov002_0225930c(void);
extern int func_ov002_02270094(int player, int index, int offset);
extern void func_ov002_022903f0(int player, int mode, int (*callback)(int,int,int));
extern int func_ov002_0229acd0(int a, int b, int c, int d);
extern void func_ov002_0229ce00(char *dst, const char *fmt, int val);


int func_ov002_022719c4(void) {
 switch(data_ov002_022cd220.phase) {
 case 0:
  switch(func_ov002_021c37e4(data_ov002_022cd220.player, data_ov002_022cd220.index)) {
  case 0: case 1: case 2: case 3: case 4:
   data_ov002_022cd220.count=0; return 1;
  case 5: case 6:
   if(data_ov002_022cd220.option==1) { data_ov002_022cd220.count=0; return 1; }
   data_ov002_022cd220.phase=10; return 0;
  default:
   if(data_ov002_022cd220.option==2) { data_ov002_022cd220.count=0; return 1; }
   data_ov002_022cd220.phase=20; return 0;
  }
 case 30:
  if(data_ov002_022cd664[data_ov002_022cd220.player]==1) data_ov002_022cf08c.dialogResult=1;
  else { char buf3[256]; func_ov002_0229ce00(buf3, (const char *)2, 3); func_ov002_021ae3a4((int)buf3); }
  data_ov002_022cd220.count=0;
  data_ov002_022cd220.phase++; return 0;
 case 31:
  if(data_ov002_022cf08c.dialogResult==0) return -1;
  if(data_ov002_022cd664[data_ov002_022cd220.player]==1)
   func_ov002_022903f0(data_ov002_022cd220.player,1,func_ov002_02270094);
  else func_ov002_02259204((int)func_ov002_02270094);
  data_ov002_022cd220.phase++; return 0;
 case 32:
  if(func_ov002_0225930c()!=0) {
   int player=data_ov002_022cf08c.selectedPlayer;
   int slot=data_ov002_022cf08c.selectedArea+data_ov002_022cf08c.selectedIndex;
   func_ov002_0229acd0(0x28,player,slot,
    data_ov002_022cf08c.players[player & 1].slots[slot].card.index*2+
    data_ov002_022cf08c.players[player & 1].slots[slot].card.player);
   data_ov002_022cd220.list[data_ov002_022cd220.count]=(unsigned char)player|((unsigned char)slot<<8);
   if(++data_ov002_022cd220.count<3) {
    if(func_ov002_021bc920(data_ov002_022cd220.player,data_ov002_022cd220.card,player,slot)!=0) {
     if(data_ov002_022cd664[data_ov002_022cd220.player]==1) data_ov002_022cf08c.dialogResult=1;
     else func_ov002_021ae3a4(0x124);
     data_ov002_022cd220.phase++;
    } else data_ov002_022cd220.phase--;
    return 0;
   }
   return 1;
  }
  func_ov002_0229acd0(0x29,0,0,0);
  data_ov002_022cd220.phase=30; return 0;
 case 33:
  if(data_ov002_022cf08c.dialogResult!=0) {
   int count=data_ov002_022cd220.count;
   data_ov002_022cd220.list[count]=data_ov002_022cd220.list[count-1];
   if(++data_ov002_022cd220.count >= 3) return 1;
  }
  data_ov002_022cf08c.dialogResult=1;
  data_ov002_022cd220.phase-=2; return 0;
 case 20:
  if(data_ov002_022cd664[data_ov002_022cd220.player]==1) data_ov002_022cf08c.dialogResult=1;
  else { char buf2[256]; func_ov002_0229ce00(buf2, (const char *)2, 2); func_ov002_021ae3a4((int)buf2); }
  data_ov002_022cd220.count=0;
  data_ov002_022cd220.phase++; return 0;
 case 21:
  if(data_ov002_022cf08c.dialogResult==0) return -1;
  if(data_ov002_022cd664[data_ov002_022cd220.player]==1)
   func_ov002_022903f0(data_ov002_022cd220.player,1,func_ov002_02270094);
  else func_ov002_02259204((int)func_ov002_02270094);
  data_ov002_022cd220.phase++; return 0;
 case 22:
  if(func_ov002_0225930c()!=0) {
   int player=data_ov002_022cf08c.selectedPlayer;
   int slot=data_ov002_022cf08c.selectedArea+data_ov002_022cf08c.selectedIndex;
   func_ov002_0229acd0(0x28,player,slot,
    data_ov002_022cf08c.players[player & 1].slots[slot].card.index*2+
    data_ov002_022cf08c.players[player & 1].slots[slot].card.player);
   data_ov002_022cd220.list[data_ov002_022cd220.count]=(unsigned char)player|((unsigned char)slot<<8);
   if(++data_ov002_022cd220.count<2) {
    if(func_ov002_021bc920(data_ov002_022cd220.player,data_ov002_022cd220.card,player,slot)!=0) {
     if(data_ov002_022cd664[data_ov002_022cd220.player]==1) data_ov002_022cf08c.dialogResult=1;
     else func_ov002_021ae3a4(0x124);
     data_ov002_022cd220.phase++;
    } else data_ov002_022cd220.phase--;
    return 0;
   }
   return 1;
  }
  func_ov002_0229acd0(0x29,0,0,0);
  data_ov002_022cd220.phase=20; return 0;
 case 23:
  if(data_ov002_022cf08c.dialogResult!=0) {
   int count=data_ov002_022cd220.count;
   data_ov002_022cd220.list[count]=data_ov002_022cd220.list[count-1];
   if(++data_ov002_022cd220.count >= 2) return 1;
  }
  data_ov002_022cf08c.dialogResult=1;
  data_ov002_022cd220.phase-=2; return 0;
 case 10:
  if(data_ov002_022cd664[data_ov002_022cd220.player]==1) data_ov002_022cf08c.dialogResult=1;
  else { func_ov002_021ae3a4(1); }
  data_ov002_022cd220.phase++; return 0;
 case 11:
  if(data_ov002_022cf08c.dialogResult==0) return -1;
  if(data_ov002_022cd664[data_ov002_022cd220.player]==1)
   func_ov002_022903f0(data_ov002_022cd220.player,1,func_ov002_02270094);
  else func_ov002_02259204((int)func_ov002_02270094);
  data_ov002_022cd220.phase++; return 0;
 case 12:
  if(func_ov002_0225930c()!=0) {
   int player=data_ov002_022cf08c.selectedPlayer;
   int slot=data_ov002_022cf08c.selectedArea+data_ov002_022cf08c.selectedIndex;
   func_ov002_0229acd0(0x28,player,slot,
    data_ov002_022cf08c.players[player & 1].slots[slot].card.index*2+
    data_ov002_022cf08c.players[player & 1].slots[slot].card.player);
   data_ov002_022cd220.count=1;
   data_ov002_022cd220.list[0]=(unsigned char)player|((unsigned char)slot<<8);
   return 1;
  }
  func_ov002_0229acd0(0x29,0,0,0);
  data_ov002_022cd220.phase=10; return 0;
 }
 return -1;
}
