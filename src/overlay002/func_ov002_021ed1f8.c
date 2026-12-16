typedef unsigned short u16;
typedef struct {
 u16 f0;
 u16 flag0:1; u16 field:5; u16 rest2:10;
 u16 unused4:6; u16 value:9; u16 rest4:1;
 u16 pad6[3]; u16 mode;
} Card021c1e44;
typedef Card021c1e44 Card;
struct Bits { unsigned id:13; unsigned bit:1; unsigned pad:8; unsigned value:8; unsigned rest:2; };
struct Entry { struct Bits card; char pad[16]; };
struct Player { char pad[48]; struct Entry cards[11]; char tail[1884]; };
extern struct Player data_ov002_022cf16c[];
extern int func_ov002_021c1e44(Card021c1e44 *a0, int a1, int a2);
extern int func_ov002_021c2084(Card *card, int side, int slot, int check);
extern int func_ov002_021baca8(int a0, int a1, int a2);
int func_ov002_021ed1f8(Card *self, int player, int idx) {
 if (self->mode != 0) {
  if (data_ov002_022cf16c[player & 1].cards[idx].card.id == 0) return 0;
  if (player == self->flag0) return 0;
  if (func_ov002_021c1e44(self, player, idx) != 0) return 0;
  if (func_ov002_021c2084(self, player, idx, 1) == 0) return 0;
  if (idx <= 4) {
   if (func_ov002_021baca8(player, idx, 0x1434) != 0) return 0;
  }
 } else {
  if (self->flag0 != player) return 0;
  if (data_ov002_022cf16c[player & 1].cards[idx].card.id == 0) return 0;
  if (data_ov002_022cf16c[player & 1].cards[idx].card.value * 2 +
      data_ov002_022cf16c[player & 1].cards[idx].card.bit == self->value) return 0;
  if (idx <= 4) {
   if (func_ov002_021baca8(player, idx, 0x1434) != 0) return 0;
  }
 }
 return 1;
}
