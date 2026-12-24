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
extern int func_ov002_022535a4(int ctx, int card_id, int arg2);
extern void func_ov002_021ae320(int a, int b);
extern int func_ov002_021e277c(int arg0);
extern void func_ov002_021d46ac(unsigned short a0, unsigned short a1, unsigned short a2, unsigned short a3);
extern void func_ov002_021e2728(int player);
extern void func_ov002_021e2a2c(int arg0);
int func_ov002_02214a54(struct Self *self) {
 if (self->blocked) return 0;
 switch (data_ov002_022ce1a8.mode) {
 case 0x80:
  if (func_ov002_022535a4(self->player, self->card, 0) == 0) {
   func_ov002_021ae320(self->player, 0xd);
   return 0;
  }
  func_ov002_021e277c(self->player);
  func_ov002_021d46ac((unsigned short)((self->player ? 0x8000 : 0) | 0x57), 0xd,
   (unsigned short)(data_ov002_022cdb98.value * 2 + data_ov002_022cdb98.bit13), 0);
  return 0x7f;
 case 0x7f:
  func_ov002_021e2728(self->player);
  func_ov002_021e2a2c(0x1e);
  func_ov002_021e2728(self->player);
  return 0;
 default: return 0;
 }
}
