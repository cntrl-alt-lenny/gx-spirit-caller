typedef unsigned short u16;
struct Info { unsigned low:9; unsigned player:1; unsigned slot:4; unsigned mid:2; unsigned flip:1; unsigned rest:15; };
struct node {
 u16 kind;
 u16 owner:1; u16 slot:5; u16 category:6; u16 mode:2; u16 rest:2;
 char pad4[16];
 struct Info info;
};
struct Entry { unsigned id:13; unsigned rest:19; char pad[16]; };
struct Player { char pad[48]; struct Entry cards[16]; char tail[1784]; };
extern struct Player data_ov002_022cf16c[];

int func_ov002_0220e040(struct node *self, int arg1) {
 if (arg1) return 0;
 if (self->category == 0x21) {
  int player = self->info.player;
  if ((player ^ self->info.flip) == self->owner) return 0;
  return data_ov002_022cf16c[player & 1].cards[self->info.slot].id != 0;
 }
 return 0;
}
