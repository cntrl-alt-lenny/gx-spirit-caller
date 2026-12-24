typedef unsigned int u32;
struct Source { char pad[0x2a0]; int mode; char pad2[0x18]; u32 value:8; u32 rest:24; };
struct State { char pad[0x268]; u32 low:5; u32 kind:4; u32 mid:4; u32 other:4; u32 rest:15; int unused; u32 value:8; u32 upper:24; };
extern struct Source data_ov011_021d4000;
extern struct State data_ov011_021d403c;
extern unsigned char data_ov011_021d3583[];
extern unsigned char data_ov011_021d358b[];
extern char *func_0202c0c0(int id);
extern void func_ov000_021adbdc(void);
extern void func_ov000_021adc1c(void);
extern void func_ov000_021add44(char *, int);
extern int func_ov011_021cd1fc(int);
extern void func_ov000_021adb9c(void);
extern void func_ov000_021b1b2c(int, int);
void func_ov011_021ca9e8(void) {
 struct State *s = &data_ov011_021d403c;
 int value = data_ov011_021d4000.value;
 int n;
 switch(data_ov011_021d4000.mode) {
 case 1:
  n = data_ov011_021d3583[s->kind];
  if(s->value) {
   int i = func_ov011_021cd1fc(s->value);
   func_ov000_021add44(func_0202c0c0(i + (n + 0x4b0 + data_ov011_021d358b[s->kind])), 0);
  } else if(s->other == 0) {
   func_ov000_021adc1c();
   func_ov000_021adbdc();
  } else {
   func_ov000_021add44(func_0202c0c0(n + 0x4af + value), 0);
  }
  break;
 case 0:
  if(s->kind == 0) {
   func_ov000_021adc1c();
   func_ov000_021adbdc();
   func_ov000_021adb9c();
  } else {
   if(s->kind != s->mid) func_ov000_021adb9c();
   func_ov000_021add44(func_0202c0c0(value + 0x4b9),0);
  }
  break;
 }
 func_ov000_021b1b2c(3,0);
}

