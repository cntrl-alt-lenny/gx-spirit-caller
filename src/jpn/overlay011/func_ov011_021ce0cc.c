#include <nitro/gx.h>

typedef unsigned int u32;
struct State {
 char pad0[0x238];
 int x, y;
 char pad1[0x20];
 u32 flags260;
 int mode;
 u32 low:4; u32 bit4:1; u32 selection:4; u32 mid:4; u32 next:4; u32 high:15;
 u32 unused26c;
 u32 low270:8; u32 high270:24;
 u32 unused274, unused278, unused27c;
 u32 low280:8; u32 mid280:14; u32 flag280:1; u32 high280:9;
};
extern struct State data_ov011_021d3f5c;
extern void func_ov000_021acd6c(unsigned int v);
extern void func_ov000_021ad580(int);
extern void func_ov000_021ad7fc(int);
extern void func_ov000_021af24c(unsigned int v);
extern void func_ov000_021af26c(int v);
extern void func_ov011_021c9cc0(void);
extern void func_ov011_021c9f5c(void);
extern void func_ov011_021ca244(void);
extern void func_ov011_021ca444(void);
extern void func_ov011_021cace0(int);
extern void func_ov011_021cb2f0(int);
extern void func_ov011_021cc310(void);
extern void func_ov011_021cc8f0(void);
extern void func_ov011_021ccec8(void);
extern void func_ov011_021ccf84(int arg0);
extern void func_ov011_021cd0cc(int arg0);
extern void func_ov011_021cd598(void);
extern void func_ov011_021cdad0(void);
extern void func_ov011_021cdba4(void);
extern void func_ov011_021cedf8(void);
void func_ov011_021ce0cc(int mode, int keep, int preserve) {
 struct State *s = &data_ov011_021d3f5c;
 switch (mode) {
 case 1:
  s->mode = 1;
  s->low280 = 0;
  s->next = 0;
  if (preserve == 0) s->low270 = 0;
  func_ov011_021ca444();
  func_ov011_021cb2f0(s->mode);
  func_ov011_021ca244();
  func_ov011_021cc8f0();
  func_ov011_021cdad0();
  func_ov011_021ccf84(s->selection);
  func_ov011_021cd0cc(s->selection);
  if (s->flag280) func_ov000_021acd6c(0);
  else func_ov000_021acd6c(1);
  func_ov000_021af26c((int)func_ov000_021ad580);
  func_ov000_021af24c(12);
  func_ov011_021c9cc0();
  if (keep == 0) func_ov011_021cedf8();
  func_ov011_021ccec8();
  GX_SetGraphicsMode(1,0,0);
  func_ov011_021cace0(1);
  break;
 case 0:
  s->mode = 0;
  s->low280 = 0;
  func_ov011_021ca444();
  func_ov011_021cb2f0(s->mode);
  func_ov011_021ca244();
  func_ov011_021cc8f0();
  if (keep == 0) func_ov011_021cedf8();
  func_ov011_021ccec8();
  func_ov011_021cdad0();
  GX_SetGraphicsMode(1,3,0);
  func_ov000_021acd6c(0);
  func_ov000_021af26c((int)func_ov000_021ad7fc);
  func_ov000_021af24c(5);
  func_ov011_021c9cc0();
  break;
 }
 func_ov011_021cd598();
 func_ov011_021cdba4();
 s->low = 0;
 s->flags260 &= ~0x100000;
 func_ov011_021cc310();
 func_ov011_021c9f5c();
 s->y = 0;
 s->x = 0;
}
