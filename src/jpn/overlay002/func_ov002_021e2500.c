typedef unsigned short u16;
typedef unsigned int u32;
struct Card { unsigned id:13; unsigned b13:1; unsigned mid:8; unsigned top:8; unsigned rest:2; };
struct Player { char pad[0xf8]; struct Card f8; char pad2[0x24]; struct Card cards[5]; char tail[0x734]; };
struct Out { unsigned a:9; unsigned c:1; unsigned d:4; unsigned e:1; unsigned f:1; unsigned g:1; unsigned h:1; unsigned rest:14; };
extern struct Player data_ov002_022cf08c[];
extern int func_ov002_021bcf50(int a);
extern unsigned int func_0202b824(int a);
extern unsigned int func_0202b86c(int a);
extern int func_ov002_021de390(int a, int b, int c, int d);
extern void func_ov002_02254944(int a);
extern void func_ov002_021d46ac(u16 a, u16 b, u16 c, u16 d);
extern void func_ov002_02244efc(int a, u32 b);
int func_ov002_021e2500(int player, int idx, int flag) {
 union { struct Out fields; u32 value; } out;
 struct Player *p;
 int r = func_ov002_021bcf50(player);
 int id;
 p = &data_ov002_022cf08c[player & 1];
 id = p->cards[idx].id;
 if (func_0202b824(id) == 0x16 && func_0202b86c(id) == 2) {
  if (p->f8.id != 0) func_ov002_021de390(player, 10, 0, 0);
  r = 10;
 }
 func_ov002_02254944(player);
 func_ov002_021d46ac((player ? 0x8000 : 0) | 0x50, id,
  (player & 1) | ((r & 0x1f) << 1) | ((flag & 1) << 14),
  data_ov002_022cf08c[player & 1].cards[idx].top * 2 + data_ov002_022cf08c[player & 1].cards[idx].b13);
 if (flag == 0) {
  struct Out *o = &out.fields;
  o->a = data_ov002_022cf08c[player & 1].cards[idx].top * 2 + data_ov002_022cf08c[player & 1].cards[idx].b13;
  o->c = player; o->d = idx; o->e = 0; o->f = 0; o->g = 0; o->h = 0;
  func_ov002_02244efc(10, out.value);
 }
 return r;
}
