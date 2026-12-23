#include "../game/ov002_duel.h"

struct Command {
 u16 id;
 u16 side:1; u16 slot:5; u16 pad1:6; u16 mode:2; u16 pad2:2;
 u16 pad3:6; u16 value:9; u16 pad4:1;
 int rest[4];
};

extern unsigned int func_0202b86c(int id);
extern int func_ov002_021e788c(void *self, int player, int idx);
extern void func_ov002_02253370(int player, int kind, int idx);
void func_ov002_0224d850(int player, int unused, int idx) {
 struct Command cmd;
 int *z = (int *)&cmd;
 unsigned int i = 0;
 int id;
 z[0]=0; z[1]=0; z[2]=0; z[3]=0; z[4]=0; z[5]=0;
 cmd.side=(u16)player;
 cmd.slot=11;
 cmd.mode=0;
 if (i < data_ov002_022cf08c.players[player & 1].graveCount) {
  do {
   id=data_ov002_022cf08c.players[player & 1].grave[i].id;
   if (func_0202b86c(id)==3) {
    cmd.id=id;
    cmd.value=(u16)(data_ov002_022cf08c.players[player & 1].grave[i].index*2+data_ov002_022cf08c.players[player & 1].grave[i].player);
    if (func_ov002_021e788c(&cmd,player,idx)==1)
     func_ov002_02253370(player,14,i);
   }
   i++;
  } while (i<data_ov002_022cf08c.players[player & 1].graveCount);
 }
}
