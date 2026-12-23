typedef unsigned short u16;
struct Card { unsigned id:13; unsigned rest:19; };
struct Entry { unsigned id:13; unsigned rest:19; char pad[16]; };
struct Player {
 char pad0[0x14];
 unsigned count;
 char pad1[0x18];
 struct Entry cards[5];
 char pad2[0x384];
 struct Card list[100];
 char tail[0x2c0];
};
extern struct Player data_ov002_022cf08c[];
struct State { char pad[0x494]; int index; u16 entries[128]; };
extern struct State data_ov002_022ce1a8;
extern unsigned data_ov002_022cf0a0[];
extern int func_ov002_021c8400(int player, int slot);
extern unsigned int func_0202b854(int id);
extern unsigned int func_0202b824(int id);
extern int func_ov002_021c3304(int a, int b, int c);
extern int func_ov002_0224ad54(int n, int target);
extern void func_ov002_02253370(int player, int kind, int idx);
void func_ov002_0224add0(int player) {
 int flags[13];
 int n, i, k;
 unsigned j;
 n = 0;
 for (i = 1; i <= 12; i++) flags[i] = 0;
 for (i = 0; i <= 4; i++) {
  if (((struct Player *)((char *)data_ov002_022cf08c + (player & 1) * 0x868))->cards[i].id != 0) {
   data_ov002_022ce1a8.entries[(data_ov002_022ce1a8.index + n) & 0x7f] = func_ov002_021c8400(player, i);
   n++;
  }
 }
 j = 0;
 if (*(unsigned *)((char *)data_ov002_022cf0a0 + (player & 1) * 0x868) <= j) return;
 do {
  int id = ((struct Player *)((char *)data_ov002_022cf08c + (player & 1) * 0x868))->list[j].id;
  k = func_0202b854(id);
  if (func_0202b824(id) == 3 && func_ov002_021c3304(player, player, j) != 0) {
   if (flags[k] || func_ov002_0224ad54(n - 1, k)) {
    flags[k] = 1;
    func_ov002_02253370(player, 14, j);
   }
  }
  j++;
 } while (j < ((struct Player *)((unsigned)data_ov002_022cf08c + (player & 1) * 0x868))->count);
}
