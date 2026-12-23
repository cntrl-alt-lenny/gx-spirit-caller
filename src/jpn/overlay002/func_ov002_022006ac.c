typedef unsigned short u16;
struct Node { u16 kind; u16 owner:1; u16 slot:5; u16 category:6; u16 mode:2; u16 rest:2; u16 pad4:6; u16 code:9; u16 rest4:1; };
struct Card { unsigned id:13; unsigned flag:1; unsigned pad:8; unsigned index:8; unsigned rest:2; };
struct Player { int life; char pad4[8]; unsigned count; char pad10[272]; struct Card cards[0x1d2]; };
struct Count { unsigned count; char pad[2148]; };
struct State { char pad[0xcec]; int player; char pad2[8]; int phase; };
struct History { u16 pad:6; u16 code:9; u16 rest:1; char tail[22]; };
struct Global { char pad[0x484]; int count; };
extern struct State data_ov002_022d008c;
extern struct Player data_ov002_022cf08c[];
extern struct Count data_ov002_022cf098[];
extern struct Global data_ov002_022ce1a8;
extern struct History data_ov002_022ce4ac[];
extern int func_ov002_0226ea58(int a, int b);
int func_ov002_022006ac(struct Node *self) {
 int active;
 int i, count;
 if (data_ov002_022d008c.player == self->owner) {
  active = data_ov002_022d008c.phase == 2 || data_ov002_022d008c.phase == 4;
 } else { active = data_ov002_022d008c.phase == 3; }
 if (active && data_ov002_022cf08c[self->owner & 1].life > 500) {
  count = 0;
  i=0;
  if (i < data_ov002_022cf098[self->owner & 1].count) do {
   if (func_ov002_0226ea58(self->owner, data_ov002_022cf08c[self->owner & 1].cards[i].flag + (data_ov002_022cf08c[self->owner & 1].cards[i].index << 1))) count++;
   i++; } while (i < data_ov002_022cf08c[self->owner & 1].count);
  if (count != 0) {
   for (i=data_ov002_022ce1a8.count-1; i>=0; i--) {
    if (data_ov002_022ce4ac[i].code != self->code) break;
    count--;
   }
   if (count != 0) return 2;
  }
 }
 return self->mode != 3;
}
