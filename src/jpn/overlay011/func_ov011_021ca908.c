typedef unsigned int u32;
struct Source { char pad[0x2a0]; int mode; char pad2[0x18]; u32 value:8; u32 rest:24; };
struct State { char pad[0x268]; u32 low:5; u32 kind:4; u32 mid:4; u32 other:4; u32 rest:15; int unused; u32 value:8; u32 upper:24; };
extern struct Source data_ov011_021d3f20;
extern struct State data_ov011_021d3f5c;
extern unsigned char data_ov011_021d3493[];
extern unsigned char data_ov011_021d349b[];
extern char *func_0202c06c(int id);
extern int func_ov000_021adafc(void);
extern void func_ov000_021adb3c(void);
extern void func_ov000_021adb50(int);
extern void func_ov000_021adb70(char *);
extern void func_ov000_021adc64(char *, int);
extern int func_ov011_021cd138(int);
extern void func_ov000_021adabc(void);
extern void func_ov000_021b1a40(int, int);
void func_ov011_021ca908(void) {
 struct State *s = &data_ov011_021d3f5c;
 int value = data_ov011_021d3f20.value;
 int n;
 switch(data_ov011_021d3f20.mode) {
 case 1:
  n = data_ov011_021d3493[s->kind];
  if(s->value) {
   int i = func_ov011_021cd138(s->value);
   func_ov000_021adc64(func_0202c06c(i + (n + 0x4b0 + data_ov011_021d349b[s->kind])), 0);
  } else if(s->other == 0) {
   func_ov000_021adb3c();
   func_ov000_021adafc();
  } else {
   func_ov000_021adc64(func_0202c06c(n + 0x4af + value), 0);
  }
  break;
 case 0:
  if(s->kind == 0) {
   func_ov000_021adb3c();
   func_ov000_021adafc();
   func_ov000_021adabc();
  } else {
   if(s->kind == s->mid) {
    func_ov000_021adb50(9);
    func_ov000_021adb70(func_0202c06c(0x4b2));
   } else {
    func_ov000_021adabc();
   }
   func_ov000_021adc64(func_0202c06c(value + 0x4b9), 0);
  }
  break;
 }
 func_ov000_021b1a40(3,0);
}

