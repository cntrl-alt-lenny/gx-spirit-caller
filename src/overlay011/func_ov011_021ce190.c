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
extern struct State data_ov011_021d403c;
extern void func_ov000_021ace4c(unsigned int v);
extern void func_ov000_021ad660(int);
extern void func_ov000_021ad8dc(int);
extern void func_ov000_021af338(unsigned int v);
extern void func_ov000_021af358(int v);
extern void func_ov011_021c9da0(void);
extern void func_ov011_021ca03c(void);
extern void func_ov011_021ca324(void);
extern void func_ov011_021ca524(void);
extern void func_ov011_021cada4(int);
extern void func_ov011_021cb3b4(int);
extern void func_ov011_021cc3d4(void);
extern void func_ov011_021cc9b4(void);
extern void func_ov011_021ccf8c(void);
extern void func_ov011_021cd048(int arg0);
extern void func_ov011_021cd190(int arg0);
extern void func_ov011_021cd65c(void);
extern void func_ov011_021cdb94(void);
extern void func_ov011_021cdc68(void);
extern void func_ov011_021ceebc(void);
void func_ov011_021ce190(int mode, int keep, int preserve) {
 struct State *s = &data_ov011_021d403c;
 switch (mode) {
 case 1:
  s->mode = 1;
  s->low280 = 0;
  s->next = 0;
  if (preserve == 0) s->low270 = 0;
  func_ov011_021ca524();
  func_ov011_021cb3b4(s->mode);
  func_ov011_021ca324();
  func_ov011_021cc9b4();
  func_ov011_021cdb94();
  func_ov011_021cd048(s->selection);
  func_ov011_021cd190(s->selection);
  if (s->flag280) func_ov000_021ace4c(0);
  else func_ov000_021ace4c(1);
  func_ov000_021af358((int)func_ov000_021ad660);
  func_ov000_021af338(12);
  func_ov011_021c9da0();
  if (keep == 0) func_ov011_021ceebc();
  func_ov011_021ccf8c();
  GX_SetGraphicsMode(1,0,0);
  func_ov011_021cada4(1);
  break;
 case 0:
  s->mode = 0;
  s->low280 = 0;
  func_ov011_021ca524();
  func_ov011_021cb3b4(s->mode);
  func_ov011_021ca324();
  func_ov011_021cc9b4();
  if (keep == 0) func_ov011_021ceebc();
  func_ov011_021ccf8c();
  func_ov011_021cdb94();
  GX_SetGraphicsMode(1,3,0);
  func_ov000_021ace4c(0);
  func_ov000_021af358((int)func_ov000_021ad8dc);
  func_ov000_021af338(5);
  func_ov011_021c9da0();
  break;
 }
 func_ov011_021cd65c();
 func_ov011_021cdc68();
 s->low = 0;
 s->flags260 &= ~0x100000;
 func_ov011_021cc3d4();
 func_ov011_021ca03c();
 s->y = 0;
 s->x = 0;
}
