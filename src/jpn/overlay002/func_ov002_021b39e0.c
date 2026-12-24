#include "../game/ov002_duel.h"

struct Command {
 u16 id;
 u16 side:1; u16 slot:5; u16 pad1:6; u16 mode:2; u16 pad2:2;
 u16 pad3:6; u16 value:9; u16 pad4:1;
 int rest[4];
};

extern int func_ov002_021b3538(int player,int idx);
extern int Ov002_GetSlotCardId(int player,int idx);
extern int func_ov002_021b3414(int row_sel,int col_idx,int lo_want,int hi_want);
extern int func_ov002_021e788c(void *self,int player,int idx);
int func_ov002_021b39e0(int a,int b,int c,int d) {
 int link;
 struct Command cmd;
 int *z;
 Ov002Slot *p;

 link=func_ov002_021b3538(a,b);
 z=(int *)&cmd;
 z[0]=0; z[1]=0; z[2]=0; z[3]=0; z[4]=0; z[5]=0;
 cmd.id=Ov002_GetSlotCardId(a,b);
 cmd.side=(u16)a;
 cmd.slot=(u16)b;
 cmd.mode=0;
 p=&data_ov002_022cf08c.players[a&1].slots[b];
 cmd.value=(u16)(p->card.player+(p->card.index<<1));
 if(link!=0xffff) {
  int kind=func_ov002_021b3414(link&0xff,(link>>8)&0xff,a,b);
  switch(kind) { case 12: case 13: return 0; }
 }
 return func_ov002_021e788c(&cmd,c,d)==1;
}
