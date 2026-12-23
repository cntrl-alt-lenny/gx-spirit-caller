typedef unsigned short u16;
typedef unsigned char u8;
struct Node { u16 pair; u16 kind:4; u16 count:4; u16 rest:8; u16 time; u16 next; };
struct Card { unsigned id:13; unsigned rest:19; char pad[6]; u16 chain; char tail[8]; };
struct Player { char pad[48]; struct Card cards[12]; char tail[1864]; };
struct State { char pad[0xcec]; int side; unsigned time; };
extern struct Node data_ov002_022d0658[];
extern struct Player data_ov002_022cf16c[];
extern struct State data_ov002_022d016c;
extern void func_ov002_021b1d84(int index);
extern void func_ov002_021b20cc(int idx, u16 id, int flag);
void func_ov002_021b27f8(void) {
 int i, p, j, k;
 struct Node *n=data_ov002_022d0658; for (i=1;i<256;i++,n++) {
  switch(n->kind) {
  case 1: case 2:
   if(n->count) n->count=(u16)(n->count-1);
   else func_ov002_021b1d84(i);
   break;
  case 7:
   switch(data_ov002_022cf16c[(u8)n->pair & 1].cards[(u8)(n->pair>>8)].id) {
   case 0x175d:
    if(data_ov002_022d016c.time>n->time) func_ov002_021b1d84(i);
    break;
   }
   break;
  }
 }
 for(p=0;p<2;p++) {
  for(j=5;j<=10;j++) {
   if(data_ov002_022cf16c[p&1].cards[j].id==0x1390) {
    struct Player *op = &data_ov002_022cf16c[(1-data_ov002_022d016c.side)&1];
    for(k=5;k<=10;k++) {
     if(op->cards[k].id) {
      func_ov002_021b20cc(op->cards[k].chain,(u8)p|((u8)j<<8),1);
     }
    }
   }
  }
 }
}
