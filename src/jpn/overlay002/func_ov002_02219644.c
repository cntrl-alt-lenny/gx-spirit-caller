typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
struct node {
 u16 id; u16 info;
 u16 pad:2; u16 flag:1; u16 rest4:13;
 u16 count0:8; u16 count:8;
 u16 arr8[5]; u16 f18;
};
struct Record { u32 card:13; u32 bit:1; u32 pad:8; u32 value:8; u32 pad2:2; };
struct Player { char pad[0x418]; struct Record cards[0x114]; };
struct State { char pad[0x5a8]; int state; int index; int mask; };
extern struct State data_ov002_022ce1a8;
extern struct Player data_ov002_022cf08c[];
extern u16 func_ov002_0223dda4(struct node *arg0, int arg1);
struct Node0223def4;
extern int func_ov002_0223de04(struct Node0223def4 *self, int idx);
extern int func_02030538(int a);
extern int func_ov002_021b3d48(int arg0, int arg1, int arg2);
extern int func_ov002_021b98d4(int player, int id);
extern int func_ov002_021bc538(int arg0);
extern int func_ov002_021c3304(int a, int b, int c);
extern int func_ov002_021c9d10(int arg);
extern int func_ov002_021ca1d8(int a);
/* The first argument is a player number, as passed by the original caller. */
extern void func_ov002_021e267c(int self, int a, int b, int c);
extern void func_ov002_021e2a4c(int unused0);
extern void func_ov002_021e2b6c(int unused0);
extern void func_ov002_0227ab74(int a, struct Record *b, int c, int d, u32 e);
extern int func_ov002_0227acc8(int side, void *p, int c, int d);
int func_ov002_02219644(struct node *self) {
 int player = (u8)func_ov002_0223dda4(self, data_ov002_022ce1a8.index);
 int idx;
 struct Record *card;
 if (self->flag) return 0;
 switch (data_ov002_022ce1a8.state) {
 case 0x80:
  data_ov002_022ce1a8.index = 0;
  idx = func_ov002_021ca1d8(0);
  data_ov002_022ce1a8.mask = idx | (func_ov002_021ca1d8(1) << 1);
  func_ov002_021e2a4c(data_ov002_022ce1a8.mask);
  return 0x7f;
 case 0x7f:
  if (data_ov002_022ce1a8.index < self->count && func_ov002_021bc538(player) != 0 && ((data_ov002_022ce1a8.mask >> player) & 1)) {
   idx = func_ov002_021b98d4(player, func_ov002_0223de04((struct Node0223def4 *)self, data_ov002_022ce1a8.index));
   if (idx >= 0 && func_ov002_021c3304(player, player, idx) != 0) {
    card = &data_ov002_022cf08c[player & 1].cards[idx];
    switch (self->id) {
    case 0x133b:
     if (card->card == self->id) {
      if (func_ov002_021b3d48(player, 11, self->id) >= 10) break;
      func_ov002_021e267c(player, self->id, 1, 0);
     }
     func_ov002_0227acc8(player, card, func_02030538(card->card) != 0, self->id << 16);
     break;
    case 0x1365:
     if (func_ov002_021c9d10(player) != 0)
      func_ov002_0227ab74(player, card, 0, 1, self->id << 16);
     break;
    case 0x1990:
     func_ov002_0227ab74(player, card, 1, 1, self->id << 16);
     break;
    }
   }
  }
  return 0x7e;
 case 0x7e:
  data_ov002_022ce1a8.index++;
  return data_ov002_022ce1a8.index >= 2 ? 100 : 0x7f;
 case 100:
  func_ov002_021e2b6c(data_ov002_022ce1a8.state);
  return 0;
 }
 return 0;
}
