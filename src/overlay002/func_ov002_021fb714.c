#include "game/ov002_duel.h"

typedef struct {
 unsigned short id;
 unsigned short side:1, index:5, rest:10;
 unsigned short pad4:6, slot:9, rest4:1;
 unsigned short f6, result;
} Self;
typedef struct { char pad[0x5b4]; int state; } State;
extern State data_ov002_022ce288;
extern int data_ov002_022cd744[];

extern int func_ov002_021ff46c(Self *p, int unused1);
extern int func_ov002_0227ddf8(Self *p);
extern int func_ov002_021ae4bc(int self, int idx);
extern void func_ov002_021df62c(int arg0, int arg1, int idx);
extern int func_ov002_022536e8(void *self, int arg1, int arg2);
extern void func_ov002_021ae400(int a, int b);
extern void func_ov002_02290500(int a, int b, int (*callback)(int,int,int));
extern void func_ov002_022592ec(int arg0);
extern int func_ov002_022593f4(void);
extern void func_ov002_021e278c(int arg0, int arg1);
extern void func_ov002_021e276c(int player, int a, int b, int c);
extern int func_ov002_022107b4(int a, int b, int c);
int func_ov002_021fb714(Self *p, int arg1) {
 unsigned int i;
 int last, count;
 switch(data_ov002_022ce288.state) {
 case 0:
  if(func_ov002_021ff46c(p,arg1)==0) return -1;
  if(data_ov002_022cd744[p->side]==1) data_ov002_022cf16c.dialogResult=func_ov002_0227ddf8(p);
  else func_ov002_021ae4bc(250,p->slot);
  data_ov002_022ce288.state++;
  return 0;
 case 1:
  if(data_ov002_022cf16c.dialogResult==0) return -1;
  func_ov002_021df62c(p->side,p->index,p->slot);
  count=0;
  i=0;
  if(i<data_ov002_022cf16c.players[p->side & 1].handCount) {
   do {
    if(func_ov002_022536e8(p->side,p->id,i)!=0) { last=i; count++; }
    i++;
   } while(i<data_ov002_022cf16c.players[p->side & 1].handCount);
  }
  if(count==0) return -1;
  if(count==1) {
   p->result=data_ov002_022cf16c.players[p->side & 1].hand[last].player + data_ov002_022cf16c.players[p->side & 1].hand[last].index*2;
   data_ov002_022ce288.state=4;
   return 0;
  }
  data_ov002_022ce288.state++;
  return 0;
 case 2:
  func_ov002_021ae400(p->side,0x11e);
  if(data_ov002_022cd744[p->side]==1) func_ov002_02290500(p->side,p->id,func_ov002_022107b4);
  else func_ov002_022592ec((int)func_ov002_022107b4);
  data_ov002_022ce288.state++;
  return 0;
 case 3:
  if(func_ov002_022593f4()!=0) {
   p->result=data_ov002_022cf16c.players[data_ov002_022cf16c.selectedPlayer & 1].hand[data_ov002_022cf16c.selectedIndex].player + data_ov002_022cf16c.players[data_ov002_022cf16c.selectedPlayer & 1].hand[data_ov002_022cf16c.selectedIndex].index*2;
   data_ov002_022ce288.state++;
   return 0;
  }
  data_ov002_022ce288.state--;
  return 0;
 case 4:
  func_ov002_021e278c(p->side,p->result);
  func_ov002_021e276c(p->side,p->id,5,p->slot);
  return 1;
 }
 return 0;
}
