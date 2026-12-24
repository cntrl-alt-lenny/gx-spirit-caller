struct Self {
 unsigned short card;
 unsigned short player:1;
 unsigned short rest:15;
 unsigned short pad:2;
 unsigned short blocked:1;
 unsigned short rest4:13;
};
struct State { char pad[0x5a8]; int mode; };
struct Ctrl {
 char pad[0x10];
 unsigned int a:13;
 unsigned int bit13:1;
 unsigned int b:8;
 unsigned int value:8;
 unsigned int c:2;
};
extern struct State data_ov002_022ce1a8;
extern struct Ctrl data_ov002_022cdb98;
extern int Ov002_ListCards(int ctx, int card_id, int arg2);
extern void func_ov002_021ae320(int a, int b);
extern void Ov002_QueueDeckShuffle(int arg0);
extern void Ov002_QueueCommand(unsigned short a0, unsigned short a1, unsigned short a2, unsigned short a3);
extern void Ov002_QueueFlipDeckTopDisplay(int player);
extern void Ov002_QueueWait(int arg0);
int Ov002_ResolveDrillBug(struct Self *self) {
 if (self->blocked) return 0;
 switch (data_ov002_022ce1a8.mode) {
 case 0x80:
  if (Ov002_ListCards(self->player, self->card, 0) == 0) {
   func_ov002_021ae320(self->player, 0xd);
   return 0;
  }
  Ov002_QueueDeckShuffle(self->player);
  Ov002_QueueCommand((unsigned short)((self->player ? 0x8000 : 0) | 0x57), 0xd,
   (unsigned short)(data_ov002_022cdb98.value * 2 + data_ov002_022cdb98.bit13), 0);
  return 0x7f;
 case 0x7f:
  Ov002_QueueFlipDeckTopDisplay(self->player);
  Ov002_QueueWait(0x1e);
  Ov002_QueueFlipDeckTopDisplay(self->player);
  return 0;
 default: return 0;
 }
}
