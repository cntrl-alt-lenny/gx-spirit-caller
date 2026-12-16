typedef unsigned short u16;
typedef unsigned int u32;
struct Command {
 u16 id;
 u16 side:1; u16 slot:5; u16 pad1:6; u16 mode:2; u16 pad2:2;
 u16 pad3:6; u16 value:9; u16 pad4:1;
 int rest[4];
};
struct Card { u32 id:13; u32 flag:1; u32 pad:8; u32 value:8; u32 tail:2; };
struct Player { char pad[0x14]; u32 count; char gap[0x400]; struct Card cards[276]; };
struct CountRow { u32 count; char pad[0x864]; };
extern struct Player data_ov002_022cf16c[];
extern struct CountRow data_ov002_022cf180[];
extern unsigned int func_0202b8c0(int id);
extern int func_ov002_021e797c(void *self, int player, int idx);
extern void func_ov002_02253458(int player, int kind, int idx);
void func_ov002_0224d938(int player, int unused, int idx) {
 struct Command cmd;
 int *z = (int *)&cmd;
 unsigned int i = 0;
 int id;
 z[0]=0; z[1]=0; z[2]=0; z[3]=0; z[4]=0; z[5]=0;
 cmd.side=(u16)player;
 cmd.slot=11;
 cmd.mode=0;
 if (i < data_ov002_022cf180[player & 1].count) {
  do {
   id=data_ov002_022cf16c[player & 1].cards[i].id;
   if (func_0202b8c0(id)==3) {
    cmd.id=id;
    cmd.value=(u16)(data_ov002_022cf16c[player & 1].cards[i].value*2+data_ov002_022cf16c[player & 1].cards[i].flag);
    if (func_ov002_021e797c(&cmd,player,idx)==1)
     func_ov002_02253458(player,14,i);
   }
   i++;
  } while (i<data_ov002_022cf16c[player & 1].count);
 }
}
