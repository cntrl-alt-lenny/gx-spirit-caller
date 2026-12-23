typedef unsigned short u16;
struct Node { u16 id; u16 owner:1; u16 rest:15; };
struct Entry { char pad[8]; u16 value; char tail[10]; };
struct Player { char pad[48]; struct Entry entries[5]; char tail[2004]; };
struct State { int side; int player; int mode; char pad[20]; int slot; };
struct List { char pad[0x5d4]; unsigned count; char pad2[4]; unsigned char types[32]; int active[32]; };
extern struct State data_ov002_022cd314;
extern struct List data_ov002_022ce1a8;
extern struct Player data_ov002_022cf08c[];
extern int func_ov002_021c2d54(int player, int arg1);
extern int func_ov002_021ca5b8(int arg0, int arg1);
extern int func_ov002_021b9dec(int a, int b);
extern int func_0202f478(int x);
extern int func_0202f4ac(int x);
int func_ov002_0220e2d8(struct Node *self) {
 unsigned i;
 if (func_ov002_021c2d54(self->owner,self->id)<0) return 0;
 if (func_ov002_021ca5b8(self->owner,self->owner)==0) return 0;
 for (i=0; i<data_ov002_022ce1a8.count; i++) {
  if (data_ov002_022ce1a8.types[i]==0x12 && data_ov002_022ce1a8.active[i]!=0 &&
      data_ov002_022cd314.side==1-self->owner && data_ov002_022cd314.mode==0 &&
      data_ov002_022cf08c[data_ov002_022cd314.player & 1].entries[data_ov002_022cd314.slot].value!=0) {
   switch (self->id) {
   case 0x1aac:
    if (func_0202f478(func_ov002_021b9dec(data_ov002_022cd314.player,data_ov002_022cd314.slot))==0) return 0;
    break;
   case 0x1b2c:
    if (func_0202f4ac(func_ov002_021b9dec(data_ov002_022cd314.player,data_ov002_022cd314.slot))==0) return 0;
    break;
   }
   return 1;
  }
 }
 return 0;
}
