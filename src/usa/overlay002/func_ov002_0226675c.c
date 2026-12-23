typedef unsigned short u16;
struct Ctr { char pad[0xd28]; unsigned cnt; };
struct Card { unsigned id:13; unsigned flag:1; unsigned mid:8; unsigned a:8; unsigned rest:2; };
extern struct Ctr data_ov002_022d008c;
extern char data_ov002_022cf08c[];
extern char data_ov002_022cf0c4[];
extern char data_ov002_022cf0cc[];
extern int func_ov002_021b9dec(int player, int idx);
extern int func_ov002_021b9c54(int arg0, int arg1);
extern int func_ov002_021d9054(int arg0, int arg1, int arg2);
extern int func_ov002_021e2fc4(int arg0, int arg1, int arg2);
int func_ov002_0226675c(int player) {
 if (data_ov002_022d008c.cnt <= 5) {
  int p = player & 1;
  int n;
  int io;
  int po = p * 0x868;
  do {
   n = data_ov002_022d008c.cnt + 5;
   if (func_ov002_021b9dec(player, n) == 0x1a7e) {
    io = n * 0x14;
    if (*(u16 *)(data_ov002_022cf08c + po + io + 0x38) && func_ov002_021b9c54(player, n)) {
    unsigned w;
    unsigned h;
    func_ov002_021d9054(player, n, 1);
    w = *(unsigned *)(io + (data_ov002_022cf0cc + po));
    h = *(u16 *)(io + (data_ov002_022cf0c4 + po));
    if ((h & ~((w >> 6) & 1)) & ~(((w >> 1) | (w >> 2)) & 1)) {
     struct Card *c = (struct Card *)(data_ov002_022cf08c + po + 0x30 + io);
     func_ov002_021e2fc4((((unsigned)player << 31) & 0x80000000) | 0x4200000 | (((unsigned)n << 16) & 0x1f0000) | 0x1a7e, (u16)(c->a * 2 + c->flag), 0);
    }
    data_ov002_022d008c.cnt++;
    return 0;
    }
   }
   data_ov002_022d008c.cnt++;
  } while (data_ov002_022d008c.cnt <= 5);
 }
 return 1;
}
