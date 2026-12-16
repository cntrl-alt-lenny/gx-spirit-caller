typedef unsigned int u32;
struct View { char pad[0x220]; int f220; char pad224[0x8c]; unsigned low:21; unsigned state:8; unsigned hi:3; };
struct Config { char pad[0x1e4]; int f1e4; int f1e8; u32 f1ec; char pad1f0[0x70]; u32 f260; int f264; u32 f268; u32 f26c; u32 f270; unsigned low:21; unsigned state:8; unsigned hi:3; unsigned mode:4; unsigned flag:1; unsigned rest:27; };
extern struct View data_ov011_021d4000;
extern struct Config data_ov011_021d403c;
extern char *GetSystemWork(void);
extern int func_02018b48(void);
extern char *func_02018b94(void);
extern int func_0201be98(void);
extern int func_0201bf04(char *);
extern int func_0201bf4c(void);
extern void func_0201c198(int);
extern void func_0201c6a0(void);
extern void func_ov000_021ace4c(unsigned int);
extern unsigned func_ov000_021ace6c(void);
extern void func_ov000_021ace84(unsigned int);
extern void func_ov000_021acef8(int);
extern unsigned func_ov000_021ad484(void);
extern void func_ov000_021adc30(unsigned int);
extern void func_ov000_021aed18(unsigned int);
extern int func_ov000_021af378(void);
extern void func_ov011_021c9d80(void);
extern void func_ov011_021c9e98(int);
extern void func_ov011_021ca600(void);
extern void func_ov011_021ca630(void);
extern unsigned func_ov011_021ca664(void);
extern void func_ov011_021ca9e8(void);
extern void func_ov011_021cb218(void);
extern void func_ov011_021cdc68(void);
extern void func_ov011_021cf3dc(void);
/* Original calls supply no argument although the C definition takes void *. */
extern void func_ov011_021c9d60();
extern void func_ov000_021b12a4(int);
extern void func_ov000_021b13f4(int);
extern int func_ov000_021b142c(void);
void func_ov011_021cf640(void) {
 struct Config *p = &data_ov011_021d403c;
 switch (data_ov011_021d4000.state) {
 case 0: break;
 case 1:
  if (func_ov000_021ace6c() && func_ov000_021ad484()) func_ov011_021c9d80();
  p->state++;
  break;
 case 2:
  if (func_ov000_021af378() == 0) {
   p->f1e4 = 0; p->f1ec = 0;
   if (p->mode == 1) {
    func_0201bf04((char *)p + 0x1dc);
    func_0201c6a0();
    func_ov000_021b12a4(*(int *)func_02018b94());
    *(u32 *)((char *)p + 0x278) &= ~0x10;
    func_ov011_021c9e98(0);
   } else func_ov011_021cf3dc();
   func_ov000_021b13f4(1);
   func_ov000_021ace84(1);
   func_ov000_021ace4c(0);
   {
    struct Config *q = &data_ov011_021d403c;
    int ok;
    if (data_ov011_021d4000.f220) ok=0;
    else if ((*(u32 *)(GetSystemWork()+0x8e8)<<11)>>31) ok=0;
    else if ((*(u32 *)(GetSystemWork()+0x8e8)<<12)>>31) ok=1;
    else if ((*(u32 *)((char *)q+0x274)<<23)>>31) ok=0;
    else if (q->f1ec & 0x3e000) ok=0;
    else ok=1;
    if (ok && func_ov000_021ad484()==0) {
     *(u32 *)(GetSystemWork()+0x8e8) &= ~0x80000;
     func_ov011_021c9d60();
    }
   }
   *(u32 *)(GetSystemWork()+0x8e8) &= ~0x100000;
   func_ov000_021acef8(0);
   func_ov000_021adc30(9);
   func_ov011_021ca630();
   p->state++;
  }
  func_ov011_021cb218();
  break;
 case 3:
  if (func_ov000_021af378()==0 && func_ov011_021ca664()==0) {
   if (p->f264==1) {
    *(unsigned short *)0x0400000c=(*(unsigned short *)0x0400000c & ~3)|1;
    *(unsigned short *)0x0400000e=(*(unsigned short *)0x0400000e & ~3)|1;
   }
   func_ov000_021aed18(0);
   func_ov000_021b13f4(0);
   p->state++;
  }
  func_ov011_021cb218();
  break;
 case 4:
  if (func_ov000_021b142c()==0) return;
  *(unsigned short *)0x0400000e=(*(unsigned short *)0x0400000e & ~3)|2;
  func_ov000_021aed18(1);
  if (func_02018b48()==0) {
   unsigned v, w;
   func_0201c198(5);
   v=func_0201bf4c();
   w = func_0201be98();
   p->flag = w | v;
   if ((*(u32 *)((char *)p+0x278)<<27)>>31 == 0) func_ov011_021cdc68();
   if (p->f264 && ((*(u32 *)((char *)p+0x278)<<27)>>31)==0 && ((*(u32 *)((char *)p+0x274)<<23)>>31)==0) func_ov011_021c9d80();
   *(u32 *)((char *)p+0x274)&=~0x100;
   p->f260 &= ~0x100000;
  }
  p->state++;
  break;
 case 5:
  if (func_ov000_021af378()) return;
  if (func_ov000_021ad484()==0) {
   if(p->f264==0) func_ov000_021ace4c(0); else func_ov000_021ace4c(1);
   func_ov000_021ace84(0); func_ov000_021acef8(0); func_ov011_021c9d60();
  }
  p->state++;
  break;
 case 6:
  if(func_ov000_021af378()) return;
  func_ov011_021ca600();
  if(func_02018b48()==0 && ((*(u32 *)((char *)p+0x278)<<27)>>31)==0) func_ov011_021ca9e8();
  p->state=0;
  break;
 }
}





