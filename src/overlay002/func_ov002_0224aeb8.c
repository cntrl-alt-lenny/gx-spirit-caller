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
extern struct Player data_ov002_022cf16c[];
struct State { char pad[0x494]; int index; u16 entries[128]; };
extern struct State data_ov002_022ce288;
extern unsigned data_ov002_022cf180[];
/* This call supplies only r0 and r1 to the four-argument thunk. */
extern int func_ov002_021c84e0();
extern unsigned int func_0202b8a8(int id);
extern unsigned int func_0202b878(int id);
extern int func_ov002_021c33e4(int a, int b, int c);
extern int func_ov002_0224ae3c(int n, int target);
extern void func_ov002_02253458(int player, int kind, int idx);
void func_ov002_0224aeb8(int player) {
 int flags[13];
 int n, i, k;
 unsigned j;
 n = 0;
 for (i = 1; i <= 12; i++) flags[i] = 0;
 for (i = 0; i <= 4; i++) {
  if (((struct Player *)((char *)data_ov002_022cf16c + (player & 1) * 0x868))->cards[i].id != 0) {
   data_ov002_022ce288.entries[(data_ov002_022ce288.index + n) & 0x7f] = func_ov002_021c84e0(player, i);
   n++;
  }
 }
 j = 0;
 if (*(unsigned *)((char *)data_ov002_022cf180 + (player & 1) * 0x868) <= j) return;
 do {
  int id = ((struct Player *)((char *)data_ov002_022cf16c + (player & 1) * 0x868))->list[j].id;
  k = func_0202b8a8(id);
  if (func_0202b878(id) == 3 && func_ov002_021c33e4(player, player, j) != 0) {
   if (flags[k] || func_ov002_0224ae3c(n - 1, k)) {
    flags[k] = 1;
    func_ov002_02253458(player, 14, j);
   }
  }
  j++;
 } while (j < ((struct Player *)((unsigned)data_ov002_022cf16c + (player & 1) * 0x868))->count);
}
