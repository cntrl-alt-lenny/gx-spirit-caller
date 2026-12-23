typedef unsigned int u32;
struct State {
 char pad[0x264];
 int mode;
 u32 f268;
 u32 f26c;
 u32 f270;
 unsigned low274:13; unsigned stage:8; unsigned high274:11;
 unsigned kind:4; unsigned rest278:28;
 u32 f27c, f280;
 unsigned low284:20; unsigned busy:8; unsigned flag:1; unsigned high284:3;
};
struct MainState { char pad[0x2b0]; unsigned low:13; unsigned stage:8; unsigned high:11; };
extern struct State data_ov011_021d3f5c;
extern struct MainState data_ov011_021d3f20;
extern char *GetSystemWork(void);
extern int func_02018b14(void);
extern void func_0201b7bc(void);
extern int func_0201be58(void);
extern int func_0201bf0c(void);
extern void func_0201c144(int value);
extern int func_ov000_021ab5ec(void);
extern void func_ov000_021ab660(int a, int b);
extern void func_ov011_021ca520(void);
extern void func_ov011_021cb154(void);
extern void func_ov011_021cc310(void);
extern void func_ov011_021cce78(void);
extern void func_ov011_021cd574(void);
extern void func_ov011_021cf1f4(void);
extern int func_ov011_021cf218(void);
extern void func_ov011_021cfa34(int v);
extern void func_ov011_021cfb08(void);
extern unsigned int func_ov011_021cfe84(void);
extern void func_ov011_021cfed8(int arg0);
extern void func_ov011_021d1a80(int idx);
extern int func_ov011_021d1c28(void);
int func_ov011_021cff20(void) {
 struct State *s = &data_ov011_021d3f5c;
 int result = 0;
 switch (data_ov011_021d3f20.stage) {
 case 0:
  func_0201b7bc();
  if (s->busy) s->stage = 0x16;
  else if (s->kind == 2) {
   func_ov011_021cf1f4();
   s->stage = 0x14;
  } else {
   func_0201c144(5);
   if (s->mode == 1 && (func_0201be58() || func_0201bf0c())) func_ov011_021cfed8(1);
   else func_ov011_021cfa34(1);
  }
  func_ov011_021cb154();
  func_ov011_021cd574();
  break;
 case 0x14:
  if (s->flag && !s->busy) {
   func_ov011_021cf1f4();
   s->flag = 0;
  } else if (func_ov011_021cf218() && !s->busy) {
   if (func_02018b14()) {
    if (!((*(u32 *)(GetSystemWork()+0x900) << 20) >> 31)) func_ov000_021ab660(0,16);
    s->stage++;
   } else {
    func_0201c144(5);
    if (func_0201be58() || func_0201bf0c()) s->stage = 0;
    else {
     if (s->kind == 2) {
      func_ov011_021ca520();
      func_ov011_021cc310();
      s->f268 &= ~0xf;
      func_ov011_021cce78();
      s->f270 &= ~0x10000000;
     }
     func_ov011_021cfa34(1);
     s->kind = 0;
    }
   }
  }
  func_ov011_021cb154();
  func_ov011_021cd574();
  break;
 case 0x15:
  if (func_ov000_021ab5ec()) result = 1;
  func_ov011_021cb154();
  func_ov011_021cd574();
  break;
 case 0x16:
  if (func_ov000_021ab5ec()) {
   if (!s->flag) func_ov011_021d1a80(func_ov011_021cfe84());
   s->flag = 1;
   if (!s->busy && !func_ov011_021d1c28()) s->stage = 0x14;
  }
  func_ov011_021cb154();
  func_ov011_021cd574();
  break;
 default:
  func_ov011_021cfb08();
  break;
 }
 return result;
}
