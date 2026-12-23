typedef unsigned int u32;
struct View { char pad[0x220]; int f220; char pad224[0x8c]; unsigned low:21; unsigned state:8; unsigned hi:3; };
struct Config { char pad[0x1e4]; int f1e4; int f1e8; u32 f1ec; char pad1f0[0x70]; u32 f260; int f264; u32 f268; u32 f26c; u32 f270; unsigned low:21; unsigned state:8; unsigned hi:3; unsigned mode:4; unsigned flag:1; unsigned rest:27; };
extern struct View data_ov011_021d3f20;
extern struct Config data_ov011_021d3f5c;
extern char *GetSystemWork(void);
extern int func_02018b14(void);
extern char *func_02018b60(void);
extern int func_0201be58(void);
extern int func_0201bec4(char *);
extern int func_0201bf0c(void);
extern void func_0201c144(int);
extern void func_0201c64c(void);
extern void func_ov000_021acd6c(unsigned int);
extern unsigned func_ov000_021acd8c(void);
extern void func_ov000_021acda4(unsigned int);
extern void func_ov000_021ace18(int);
extern unsigned func_ov000_021ad3a4(void);
extern void func_ov000_021adb50(unsigned int);
extern void func_ov000_021aec2c(unsigned int);
extern int func_ov000_021af28c(void);
extern void func_ov011_021c9ca0(void);
extern void func_ov011_021c9db8(int);
extern void func_ov011_021ca520(void);
extern void func_ov011_021ca550(void);
extern unsigned func_ov011_021ca584(void);
extern void func_ov011_021ca908(void);
extern void func_ov011_021cb154(void);
extern void func_ov011_021cdba4(void);
extern void func_ov011_021cf318(void);
/* Original calls supply no argument although the C definition takes void *. */
extern void func_ov011_021c9c80();
extern void func_ov000_021b11b8(int);
extern void func_ov000_021b1308(int);
extern int func_ov000_021b1340(void);
void func_ov011_021cf57c(void) {
 struct Config *p = &data_ov011_021d3f5c;
 switch (data_ov011_021d3f20.state) {
 case 0: break;
 case 1:
  if (func_ov000_021acd8c() && func_ov000_021ad3a4()) func_ov011_021c9ca0();
  p->state++;
  break;
 case 2:
  if (func_ov000_021af28c() == 0) {
   p->f1e4 = 0; p->f1ec = 0;
   if (p->mode == 1) {
    func_0201bec4((char *)p + 0x1dc);
    func_0201c64c();
    func_ov000_021b11b8(*(int *)func_02018b60());
    *(u32 *)((char *)p + 0x278) &= ~0x10;
    func_ov011_021c9db8(0);
   } else func_ov011_021cf318();
   func_ov000_021b1308(1);
   func_ov000_021acda4(1);
   func_ov000_021acd6c(0);
   {
    struct Config *q = &data_ov011_021d3f5c;
    int ok;
    if (data_ov011_021d3f20.f220) ok=0;
    else if ((*(u32 *)(GetSystemWork()+0x8e8)<<11)>>31) ok=0;
    else if ((*(u32 *)(GetSystemWork()+0x8e8)<<12)>>31) ok=1;
    else if ((*(u32 *)((char *)q+0x274)<<23)>>31) ok=0;
    else if (q->f1ec & 0x3e000) ok=0;
    else ok=1;
    if (ok && func_ov000_021ad3a4()==0) {
     *(u32 *)(GetSystemWork()+0x8e8) &= ~0x80000;
     func_ov011_021c9c80();
    }
   }
   *(u32 *)(GetSystemWork()+0x8e8) &= ~0x100000;
   func_ov000_021ace18(0);
   func_ov000_021adb50(9);
   func_ov011_021ca550();
   p->state++;
  }
  func_ov011_021cb154();
  break;
 case 3:
  if (func_ov000_021af28c()==0 && func_ov011_021ca584()==0) {
   if (p->f264==1) {
    *(unsigned short *)0x0400000c=(*(unsigned short *)0x0400000c & ~3)|1;
    *(unsigned short *)0x0400000e=(*(unsigned short *)0x0400000e & ~3)|1;
   }
   func_ov000_021aec2c(0);
   func_ov000_021b1308(0);
   p->state++;
  }
  func_ov011_021cb154();
  break;
 case 4:
  if (func_ov000_021b1340()==0) return;
  *(unsigned short *)0x0400000e=(*(unsigned short *)0x0400000e & ~3)|2;
  func_ov000_021aec2c(1);
  if (func_02018b14()==0) {
   unsigned v, w;
   func_0201c144(5);
   v=func_0201bf0c();
   w = func_0201be58();
   p->flag = w | v;
   if ((*(u32 *)((char *)p+0x278)<<27)>>31 == 0) func_ov011_021cdba4();
   if (p->f264 && ((*(u32 *)((char *)p+0x278)<<27)>>31)==0 && ((*(u32 *)((char *)p+0x274)<<23)>>31)==0) func_ov011_021c9ca0();
   *(u32 *)((char *)p+0x274)&=~0x100;
   p->f260 &= ~0x100000;
  }
  p->state++;
  break;
 case 5:
  if (func_ov000_021af28c()) return;
  if (func_ov000_021ad3a4()==0) {
   if(p->f264==0) func_ov000_021acd6c(0); else func_ov000_021acd6c(1);
   func_ov000_021acda4(0); func_ov000_021ace18(0); func_ov011_021c9c80();
  }
  p->state++;
  break;
 case 6:
  if(func_ov000_021af28c()) return;
  func_ov011_021ca520();
  if(func_02018b14()==0 && ((*(u32 *)((char *)p+0x278)<<27)>>31)==0) func_ov011_021ca908();
  p->state=0;
  break;
 }
}





