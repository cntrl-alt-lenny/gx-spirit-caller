typedef unsigned short u16;
typedef unsigned int u32;
struct Card { unsigned id:13; unsigned lo:1; unsigned mid:8; unsigned hi:8; unsigned rest:2; };
struct Entry { unsigned id:13; unsigned rest:19; u16 f4; u16 f6; u16 f8; char pad[10]; };
struct Player {
 char pad0[0x14];
 u32 count;
 char pad1[0x18];
 struct Entry cards[5];
 char gap[0x384];
 struct Card hand[110];
 char tail[0x298];
};
struct Msg {
 u16 id;
 u16 owner:1; u16 slot:5; u16 r1:6; u16 mode:2; u16 r:2;
 u16 a:6; u16 b:9; u16 c:1;
 u16 pad;
 u32 more[4];
};
extern struct Player data_ov002_022cf08c[];
struct Count { u32 count; char pad[0x864]; };
extern struct Count data_ov002_022cf0a0[];
extern int func_0202e2ec(int unused0);
extern int func_ov002_021e788c(void *self, int player, int idx);
extern void func_ov002_02253370(int player, int kind, int idx);
void func_ov002_02250774(int player) {
 int flags[5];
 struct Msg m = {0};
 int i;
 int any = 0;
 int j;
 m.owner = player;
 m.slot = 11;
 m.mode = 0;
 for (i = 0; i <= 4; i++) {
  if (data_ov002_022cf08c[player & 1].cards[i].id && data_ov002_022cf08c[player & 1].cards[i].f8) {
   any = 1;
   flags[i] = 1;
  } else {
   flags[i] = 0;
  }
 }
 if (!any) return;
 i = 0;
 if (i < data_ov002_022cf0a0[player & 1].count) {
 do {
  struct Card *c = &data_ov002_022cf08c[player & 1].hand[i];
  int id = c->id;
  if (func_0202e2ec(id) != 0) {
   m.id = id;
   m.b = c->hi * 2 + c->lo;
   for (j = 0; j <= 4; j++) {
    if (flags[j] && func_ov002_021e788c(&m, player, j) == 1) {
     func_ov002_02253370(player, 0xe, i);
     break;
    }
   }
  }
  i++;
 } while (i < data_ov002_022cf08c[player & 1].count);
 }
}
