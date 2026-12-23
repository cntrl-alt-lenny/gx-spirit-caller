typedef unsigned short u16;
struct Card { unsigned id:13; unsigned rest:19; };
extern char data_ov002_022cf08c[];
extern char data_ov002_022cf0c4[];
extern char data_ov002_022cf0cc[];
extern int func_ov002_021b4040(int arg0, int arg1, int arg2);
extern int func_ov002_021bd77c(int a, int b);
int func_ov002_021b9dec(int player, int idx) {
 int io;
 int po;
 int id;
 io = idx * 0x14;
 po = (player & 1) * 0x868;
 id = ((struct Card *)(data_ov002_022cf08c + po + 0x30 + io))->id;
 if (idx <= 4) {
  if (id == 0x1a74) {
   id = func_ov002_021b4040(player, idx, id);
   if (id == -1 || func_ov002_021bd77c(id, -1) != 0) return 0x1a74;
  }
  switch (id) {
  case 0x19a6: {
   unsigned f = *(unsigned *)(io + (data_ov002_022cf0cc + po));
   int a = (f >> 6) & 1;
   int b = ((f >> 1) | (f >> 2)) & 1;
   int h = *(u16 *)(io + (data_ov002_022cf0c4 + po));
   int r = h & ~a;
   if (r & ~b) {
    if (func_ov002_021bd77c(0x18f9, -1) == 0) return 0x18f9;
   }
   break;
  }
  case 0x19bc: {
   unsigned f = *(unsigned *)(io + (data_ov002_022cf0cc + po));
   int a = (f >> 6) & 1;
   int b = ((f >> 1) | (f >> 2)) & 1;
   int h = *(u16 *)(io + (data_ov002_022cf0c4 + po));
   int r = h & ~a;
   if (r & ~b) {
    if (func_ov002_021bd77c(0x18f6, -1) == 0) return 0x18f6;
   }
   break;
  }
  }
 }
 return id;
}
