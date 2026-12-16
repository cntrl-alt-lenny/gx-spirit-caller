typedef unsigned short u16;
struct Ctr { char pad[0xd28]; unsigned cnt; };
struct Card { unsigned id:13; unsigned flag:1; unsigned mid:8; unsigned a:8; unsigned rest:2; };
extern struct Ctr data_ov002_022d016c;
extern char data_ov002_022cf16c[];
extern char data_ov002_022cf1a4[];
extern char data_ov002_022cf1ac[];
extern int func_ov002_021b9ecc(int player, int idx);
extern int func_ov002_021b9d34(int arg0, int arg1);
extern int func_ov002_021d9144(int arg0, int arg1, int arg2);
extern int func_ov002_021e30b4(int arg0, int arg1, int arg2);
int func_ov002_02266844(int player) {
 if (data_ov002_022d016c.cnt <= 5) {
  int p = player & 1;
  int n;
  int io;
  int po = p * 0x868;
  do {
   n = data_ov002_022d016c.cnt + 5;
   if (func_ov002_021b9ecc(player, n) == 0x1a7e) {
    io = n * 0x14;
    if (*(u16 *)(data_ov002_022cf16c + po + io + 0x38) && func_ov002_021b9d34(player, n)) {
    unsigned w;
    unsigned h;
    func_ov002_021d9144(player, n, 1);
    w = *(unsigned *)(io + (data_ov002_022cf1ac + po));
    h = *(u16 *)(io + (data_ov002_022cf1a4 + po));
    if ((h & ~((w >> 6) & 1)) & ~(((w >> 1) | (w >> 2)) & 1)) {
     struct Card *c = (struct Card *)(data_ov002_022cf16c + po + 0x30 + io);
     func_ov002_021e30b4((((unsigned)player << 31) & 0x80000000) | 0x4200000 | (((unsigned)n << 16) & 0x1f0000) | 0x1a7e, (u16)(c->a * 2 + c->flag), 0);
    }
    data_ov002_022d016c.cnt++;
    return 0;
    }
   }
   data_ov002_022d016c.cnt++;
  } while (data_ov002_022d016c.cnt <= 5);
 }
 return 1;
}
