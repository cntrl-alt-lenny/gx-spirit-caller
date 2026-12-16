typedef unsigned int u32;
typedef unsigned short u16;
struct Card { unsigned id:13; unsigned side:1; unsigned rest:8; unsigned x:8; unsigned top:2; };
struct Entry { struct Card c; char pad[16]; };
struct Player { char pad[48]; struct Entry cards[10]; char tail[1904]; };
extern struct Player data_ov002_022cf16c[];
extern int func_ov002_021c1d28(int a, int b, int c);
extern int func_ov002_021ba104(int a, int b, int c);
extern int func_ov002_021b3fd8(int arg0, int arg1, int arg2, int arg3);
int func_ov002_021bd710(int a, int b) {
 int i, j;
 if (data_ov002_022cf16c[a & 1].cards[b].c.id == 0) return 0;
 for (i=0; i<2; i++) {
  if (func_ov002_021c1d28(a,b,a != i) == 0) {
   char *p = (char *)&data_ov002_022cf16c[i & 1];
   struct Card *q = (struct Card *)(p+0x94);
   char *row = p+0x64;
   for (j=5; j<10; j++, q+=5, row+=0x14) {
    if (q->id == 0x1368) {
     u32 f = *(u32 *)(row+0x40);
     u32 w = *(u16 *)(row+0x38);
     if ((w & ~((f >> 6)&1)) & ~(((f >> 1)|(f >> 2))&1)) {
      if (func_ov002_021ba104(a,b,*(int *)(row+0x3c))) {
       struct Card *c = &data_ov002_022cf16c[a & 1].cards[b].c;
       if (func_ov002_021b3fd8(i,j,0x1368,c->side+c->x*2) == 0) return 1;
      }
     }
    }
   }
  }
 }
 return 0;
}
