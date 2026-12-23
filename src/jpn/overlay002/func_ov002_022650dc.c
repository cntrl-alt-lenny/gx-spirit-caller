#include "../game/ov002_duel.h"

extern int data_ov002_022cd664[];
extern struct Other { char pad[0x488]; int flag; } data_ov002_022ce1a8;
extern int (*data_ov002_022c830c[])(int);
extern int (*data_ov002_022c8280[])(int);
extern int (*data_ov002_022c8244[])(int);
extern int func_ov002_02264bfc(int);
extern void func_ov002_021d46ac(u16,u16,u16,u16);
extern void func_ov002_02244efc(int,u32);
extern int func_ov002_021b9dec(int,int);
extern int func_ov002_021b9c54(int,int);
extern int func_ov002_021d9054(int,int,int);
extern void func_ov002_021df53c(int,int,int);
extern int func_0202b0ac(int);
extern void func_ov002_0229cd4c(char *,const char *,const char *);
extern int func_ov002_021ae3a4(int);
extern void func_ov002_0226ac6c(int,int,int,int);
extern int func_ov002_021de390(int,int,int,int);
extern int func_ov002_021b3538(int,int);
/* This call supplies only two arguments to the four-argument forwarding thunk. */
extern int func_ov002_021b9dc4();
extern int func_ov002_021c1d40(int,int,int);
extern void func_ov002_021d93bc(int,int,int,int);
extern int func_ov002_021b9af4(int,int);
extern int func_02030e50(int);
/* The original caller tests r0; the existing C definition incorrectly says void. */
extern int func_ov002_021c21bc(int,int,u16,int,int);
extern int func_ov002_021de850(int,int,int,u16);
extern int func_ov002_021b9cf4(int,int);
int func_ov002_022650dc(void) {
 int player=data_ov002_022cf08c.turnPlayer;
 int side;
 int flag=(data_ov002_022cf08c.players[player&1].slots[11].flags>>24)&1;
 char buf[256];
 if(data_ov002_022cf08c.stepState!=0 && func_ov002_02264bfc(player)==0) return 0;
 switch(data_ov002_022cf08c.stepState) {
 case 0:
  if(flag==0) func_ov002_021d46ac((player?0x8000:0)|0x11,0,0,0);
  data_ov002_022cf08c.stepState++;
  data_ov002_022cf08c.unk1d24=0;
  data_ov002_022cf08c.scanIndex=0;
  return 0;
 case 1:
  if(flag==0) { func_ov002_02244efc(5,0); data_ov002_022ce1a8.flag=0; }
  data_ov002_022cf08c.stepState++;
  return 0;
 case 2:
  if(data_ov002_022ce1a8.flag!=0) { data_ov002_022cf08c.stepState--; return 0; }
  data_ov002_022cf08c.stepState++;
  data_ov002_022cf08c.unk1d24=0;
  data_ov002_022cf08c.scanIndex=0;
 case 3:
  { u32 i;
  for(i=data_ov002_022cf08c.scanIndex;i<10;i=++data_ov002_022cf08c.scanIndex) {
   int id=func_ov002_021b9dec(player,i);
   if(id!=0 && data_ov002_022cf08c.players[player&1].slots[i].active!=0) {
    switch(id) {
    case 0xfee:
     if(data_ov002_022cf08c.scanIndex>=5 && !((data_ov002_022cf08c.players[player&1].slots[i].flags>>6)&1) && func_ov002_021b9c54(player,i)!=0) {
      func_ov002_021d9054(player,i,1); data_ov002_022cf08c.scanIndex++; return 0;
     } break;
    case 0x150e:
     if(data_ov002_022cf08c.scanIndex>=5) {
      switch(data_ov002_022cf08c.unk1d24) {
      case 0:
       func_ov002_021df53c(player,data_ov002_022cf08c.scanIndex,data_ov002_022cf08c.players[player&1].slots[data_ov002_022cf08c.scanIndex].card.index*2+data_ov002_022cf08c.players[player&1].slots[data_ov002_022cf08c.scanIndex].card.player);
       data_ov002_022cf08c.unk1d24++; break;
      case 1:
       if(data_ov002_022cf08c.players[player&1].handCount!=0) {
        if(data_ov002_022cd664[player]==1) data_ov002_022cf08c.dialogResult=1;
        else { func_ov002_0229cd4c(buf,(const char *)0xee,(const char *)func_0202b0ac(id)); func_ov002_021ae3a4((int)buf); }
       } else data_ov002_022cf08c.dialogResult=0;
       data_ov002_022cf08c.unk1d24++; break;
      case 2:
       if(data_ov002_022cf08c.dialogResult) func_ov002_0226ac6c(player,1,0,0);
       else func_ov002_021de390(player,i,0,0);
       data_ov002_022cf08c.unk1d24=0; data_ov002_022cf08c.scanIndex++; break;
      }
      return 0;
     } break;
    case 0x1a9c:
     if(data_ov002_022cf08c.scanIndex>=5 && !((data_ov002_022cf08c.players[player&1].slots[i].flags>>6)&1)) {
      int pair=func_ov002_021b3538(player,i);
      if(pair!=0xffff) {
       if(func_ov002_021b9dc4(pair&0xff,(pair>>8)&0xff)!=0 && func_ov002_021c1d40(pair&0xff,(pair>>8)&0xff,(pair&0xff)!=player)==0) {
        func_ov002_021d93bc(pair&0xff,(pair>>8)&0xff,-1,0x1a90); data_ov002_022cf08c.scanIndex++; return 0;
       }
      }
     } break;
    }
   }
  }
  }
  data_ov002_022cf08c.stepState++; data_ov002_022cf08c.scanIndex=5;
 case 4:
  { u32 i;
   for(i=data_ov002_022cf08c.scanIndex;i<10;i=++data_ov002_022cf08c.scanIndex) {
    if(data_ov002_022cf08c.players[(1-player)&1].slots[i].card.id && data_ov002_022cf08c.players[(1-player)&1].slots[i].active && func_ov002_021b9c54((1-player),i)) {
     int id=data_ov002_022cf08c.players[(1-player)&1].slots[i].card.id;
     if(id==0x1102 || id==0x1400 || id==0x1aa3) {
      func_ov002_021d9054((1-player),i,1);
      if(!flag) { int n=func_ov002_021b9af4((1-player),i); if(n+1==func_02030e50(id)) func_ov002_021de390((1-player),i,0,0); }
      data_ov002_022cf08c.scanIndex++; return 0;
     }
    }
   }
  }
  data_ov002_022cf08c.stepState++; return 0;
 case 5:
  {
   for(side=0;side<2;side++) {
    int other=player^side; int i; int p,slot;
    for(i=5;i<10;i++) {
     if(data_ov002_022cf08c.players[other&1].slots[i].card.id==0x149d && data_ov002_022cf08c.players[other&1].slots[i].active && func_ov002_021b9c54(other,i)) {
      int pair=func_ov002_021b3538(other,i);
      p=(unsigned char)pair;
      slot=(unsigned char)(pair>>8);
      if(p==player) {
       func_ov002_021d9054(other,i,1);
       if(!flag && !((data_ov002_022cf08c.players[other&1].slots[i].flags>>6)&1) && func_ov002_021b9af4(other,i)+1==2) {
        int result=0;
        func_ov002_021df53c(other,i,data_ov002_022cf08c.players[other&1].slots[i].card.index*2+data_ov002_022cf08c.players[other&1].slots[i].card.player);
        data_ov002_022cf08c.players[other&1].slots[i].card.id=0;
        if(func_ov002_021c21bc(p,slot,0x149d,i,1)) result=func_ov002_021de390(p,slot,other!=p,0x149d);
        data_ov002_022cf08c.players[other&1].slots[i].card.id=0x149d;
        if(result) func_ov002_021de850(other,i,0,0);
       }
      }
     }
    }
   }
  }
  data_ov002_022cf08c.stepState++; data_ov002_022cf08c.scanIndex=0;
 case 6:
  { u32 i;
   for(i=data_ov002_022cf08c.scanIndex;i<5;i=++data_ov002_022cf08c.scanIndex) {
    if(data_ov002_022cf08c.players[player&1].slots[i].card.id) {
     int n=func_ov002_021b9cf4(player,i);
     if(n>0) {
      func_ov002_021d46ac((player?0x8000:0)|0x47,i,n-1,0);
      if(!flag && n-1==0) { func_ov002_021de390(player,i,1,0); data_ov002_022cf08c.scanIndex++; return 0; }
     }
    }
   }
  }
  data_ov002_022cf08c.stepState++; data_ov002_022cf08c.scanIndex=0;
 case 7:
  if(flag) { data_ov002_022cf08c.stepState=20; return 0; }
  data_ov002_022cf08c.stepState=10;
 case 10:
  data_ov002_022cf08c.stepState++; data_ov002_022cf08c.unk1d24=0; data_ov002_022cf08c.scanIndex=0;
 case 11:
  while(data_ov002_022cf08c.unk1d24<42) {
   if(data_ov002_022c830c[data_ov002_022cf08c.unk1d24](player)==0) return 0;
   data_ov002_022cf08c.scanIndex=0; data_ov002_022cf08c.unk1d24++;
  }
  data_ov002_022cf08c.stepState++; data_ov002_022cf08c.unk1d24=0; data_ov002_022cf08c.scanIndex=0;
  return 0;
 case 12:
  { u32 i;
   data_ov002_022cf08c.scanIndex=0;
   for(i=0;i<35;i++) {
    if(data_ov002_022c8280[i](player)==0) return 0;
    data_ov002_022cf08c.scanIndex=0;
   }
  }
  data_ov002_022cf08c.stepState=20; data_ov002_022cf08c.unk1d24=0; data_ov002_022cf08c.scanIndex=0; return 0;
 case 20:
  while(data_ov002_022cf08c.unk1d24<5) {
   if(data_ov002_022c8244[data_ov002_022cf08c.unk1d24](player)==0) return 0;
   data_ov002_022cf08c.scanIndex=0; data_ov002_022cf08c.unk1d24++;
  }
  data_ov002_022cf08c.stepState++; data_ov002_022cf08c.unk1d24=0; data_ov002_022cf08c.scanIndex=0; return 0;
 }
 return 1;
}
