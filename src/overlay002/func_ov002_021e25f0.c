typedef unsigned short u16;
typedef unsigned int u32;
struct Card { unsigned id:13; unsigned b13:1; unsigned mid:8; unsigned top:8; unsigned rest:2; };
struct Player { char pad[0xf8]; struct Card f8; char pad2[0x24]; struct Card cards[5]; char tail[0x734]; };
struct Out { unsigned a:9; unsigned c:1; unsigned d:4; unsigned e:1; unsigned f:1; unsigned g:1; unsigned h:1; unsigned rest:14; };
extern struct Player data_ov002_022cf16c[];
extern int func_ov002_021bd030(int a);
extern unsigned int func_0202b878(int a);
extern unsigned int func_0202b8c0(int a);
extern int func_ov002_021de480(int a, int b, int c, int d);
extern void func_ov002_02254a2c(int a);
extern void func_ov002_021d479c(u16 a, u16 b, u16 c, u16 d);
extern void func_ov002_02244fe4(int a, u32 b);
int func_ov002_021e25f0(int player, int idx, int flag) {
 union { struct Out fields; u32 value; } out;
 struct Player *p;
 int r = func_ov002_021bd030(player);
 int id;
 p = &data_ov002_022cf16c[player & 1];
 id = p->cards[idx].id;
 if (func_0202b878(id) == 0x16 && func_0202b8c0(id) == 2) {
  if (p->f8.id != 0) func_ov002_021de480(player, 10, 0, 0);
  r = 10;
 }
 func_ov002_02254a2c(player);
 func_ov002_021d479c((player ? 0x8000 : 0) | 0x50, id,
  (player & 1) | ((r & 0x1f) << 1) | ((flag & 1) << 14),
  data_ov002_022cf16c[player & 1].cards[idx].top * 2 + data_ov002_022cf16c[player & 1].cards[idx].b13);
 if (flag == 0) {
  struct Out *o = &out.fields;
  o->a = data_ov002_022cf16c[player & 1].cards[idx].top * 2 + data_ov002_022cf16c[player & 1].cards[idx].b13;
  o->c = player; o->d = idx; o->e = 0; o->f = 0; o->g = 0; o->h = 0;
  func_ov002_02244fe4(10, out.value);
 }
 return r;
}
