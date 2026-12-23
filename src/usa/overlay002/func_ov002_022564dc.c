typedef unsigned short u16;
struct Entry { unsigned id:13; unsigned rest:19; int f4; u16 h8; u16 hA; int fC; unsigned flags; };
struct Player { char pad[48]; struct Entry cards[11]; char tail[1884]; };
extern struct Player data_ov002_022cf08c[];
extern char data_ov002_022d008c[];
extern char data_ov002_022ce1a8[];
extern int func_0202e3d8(int x);
extern int func_ov002_021de390(int a, int b, int c, int d);
int func_ov002_022564dc(void) {
 int side;
 int p;
 int i;
 int j;
 int cnt;
 for (p = 0; p < 2; p++) {
  side = *(int *)(data_ov002_022d008c + 0xcec) ^ p;
  for (i = 5; i < 10; i++) {
   unsigned f;
   if (data_ov002_022cf08c[side & 1].cards[i].id != 0x169a) continue;
   if (data_ov002_022cf08c[side & 1].cards[i].h8 == 0) continue;
   f = data_ov002_022cf08c[side & 1].cards[i].flags;
   if ((f >> 6) & 1) continue;
   if (((f >> 1) | (f >> 2)) & 1) {
    if (*(int *)(data_ov002_022ce1a8 + 0x484) == 0) continue;
   }
   cnt = 0;
   for (j = 0; j <= 10; j++) {
    if (data_ov002_022cf08c[side & 1].cards[j].h8 != 0) {
     unsigned g = data_ov002_022cf08c[side & 1].cards[j].flags;
     if (!(((g >> 1) | (g >> 2)) & 1)) {
      if (func_0202e3d8(data_ov002_022cf08c[side & 1].cards[j].id) != 0) cnt++;
     }
    }
   }
   if (cnt == 0) {
    func_ov002_021de390(side, i, 0, 0);
    return 1;
   }
  }
 }
 return 0;
}








