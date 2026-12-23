typedef unsigned short u16;
typedef unsigned int u32;
typedef struct { u32 a,b; char pad8[0x14]; u32 low8:8; u32 :24; char pad20[4]; u32 :17; u32 mid4:4; u32 :11; char tail[12]; } state_t;
typedef struct { u32 f0,f4,f8,fc; u16 f10,f12; u16 f14:4, flag:1, rest:11; u16 f16; u32 px:7,py:7,mode:3,rest18:15; u32 a:8; u32 b:8; u32 :16; u32 f20,f24; } Obj;
typedef struct { unsigned int f_0,f_4; } Dims02001e94;
typedef struct Record {
    unsigned char pad[0x48];
    int active;
    unsigned value;
    unsigned char a,b,c,d;
} Record;
static inline void layers(volatile u32 *reg, u32 mask, int on) {
    u32 bits = (*reg & 0x1f00) >> 8;
    if (on) *reg = (*reg & ~0x1f00) | ((bits | mask) << 8);
    else *reg = (*reg & ~0x1f00) | ((bits & ~mask) << 8);
}
typedef struct { char pad[0x44]; int active; char pad48[0x20]; int left, right;
    char pad70[0x14];
    int index;
    char pad88[0x198];
    int f220, f224, f228, f22c, f230, f234, f238; } Counters;
extern struct { char pad[0xbac]; int result; } data_021040ac;
extern struct { char pad[0xa68]; u32 flags; } data_02104f4c;
extern char data_ov004_02209d88[],data_ov004_02209da0[],data_ov004_02209db8[],data_ov004_02209dd0[],data_ov004_022915e8[];
extern state_t data_02102c90;
extern void func_02001bc8(u16 *,u16,u16);
extern void func_02001d0c(state_t *,int,int);
extern void func_02001e94(Dims02001e94 *,u16 *,int,int);
extern void func_02004f58(state_t *,const char *,void *,int,int,int);
extern int func_020054a4(const char *,int);
extern void *func_02006c0c(void *,int,int);
extern void Task_Invoke(void *);
extern int func_02008888(void);
extern void func_02009494(void *);
extern void func_02009758(int);
extern int func_0201d47c(Obj *);
extern void func_0201e5b8(Obj *);
extern const char *func_0202c0c0(int);
extern int func_02034888(int,void *,int);
extern void func_0208c884(u16 *,int);
extern void *func_0208dd9c(void);
extern int func_0208de4c(void);
extern int func_0208e0a0(void);
extern void func_0208e2f4(u16 *,int,int);
extern void func_02094504(int,void *,int);
extern void func_02094550(int *,int *,u32);
extern void func_ov004_021c9ef0(int);
extern void func_ov004_021c9fcc(void *,int,int,int,int);
extern void func_ov004_021ca4f8(void);
extern void func_ov004_021cded0(int);
extern int func_ov004_021ce364(Record *);
extern int func_ov004_021d8648(char *);
extern void func_ov004_021d8798(void *,const char *,int);
extern void func_ov004_021d8cd0(void *);
extern struct {
    Counters head;
    char pad3000[0x3000 - sizeof(Counters)];
    struct { char pad[0xcd0]; int pending; } menu;
} data_ov004_0220b500;

void func_ov004_021ce4a8(void) {
 u16 pal[16];
 Obj a;
 Obj b;
 u16 packet;
 Counters *menu;
 int t;
 char *vram;
 void *task;
 char *self=(char *)&data_ov004_0220b500.head;
 data_ov004_0220b500.head.left=data_ov004_0220b500.head.right=0;
 if(data_ov004_0220b500.menu.pending) {
  t=func_ov004_021ce364((Record *)(self+0x3cd4));
  data_021040ac.result=t;
  if(t>=0) {
   func_0208e2f4((u16 *)0x04001050,28,-16);
   func_0208c884((u16 *)0x0400106c,0);
   func_ov004_021d8648(data_ov004_022915e8);
   func_ov004_021d8798(data_ov004_022915e8,func_0202c0c0(232),1);
   func_02009494(self+0x3d28);
   func_ov004_021d8cd0(data_ov004_022915e8);
   func_0208c884((u16 *)0x0400106c,-16);
   *(u16 *)0x04001050=0;
  }
  *(int *)(self+0x3cd0)=0;
 }
 func_ov004_021ca4f8();
 func_ov004_021cded0(0);
 layers((volatile u32 *)0x04001000,15,0);
 func_02001bc8(pal,0x3860,0x779b);
 func_02094550((int *)pal,(int *)0x05000400,32);
 *(volatile u16 *)0x0400100c=(*(volatile u16 *)0x0400100c & ~3)|1;
 *(volatile u32 *)0x04001018=0;
 *(volatile u16 *)0x0400100c=(*(volatile u16 *)0x0400100c & 0x43)|0x408;
 func_02094504(0,(void *)func_0208de4c(),32);
 func_02094504(0,(void *)func_0208e0a0(),0x800);
 if(data_ov004_0220b500.head.active) {
  *(volatile u16 *)0x0400100c=(*(volatile u16 *)0x0400100c & ~3)|2;
  task=func_02006c0c(data_ov004_02209d88,4,0);
  func_0201d47c(&a);
  a.f0=(u32)task;
  a.f14=7;
  a.fc=64;
  a.f8=0;
  a.f10=256;
  func_0201e5b8(&a);
  Task_Invoke(task);
 }
 *(volatile u16 *)0x0400100e=(*(volatile u16 *)0x0400100e & ~3)|3;
 *(volatile u32 *)0x0400101c=0;
 *(volatile u16 *)0x0400100e=(*(volatile u16 *)0x0400100e & 0x43)|0x684;
 func_02094504(0,func_0208dd9c(),64);
 if(data_ov004_0220b500.head.active) task=func_02006c0c(data_ov004_02209da0,4,0);
 else task=func_02006c0c(data_ov004_02209db8,4,0);
 func_0201d47c(&b);
 b.f0=(u32)task;
 b.f14=8;
 b.fc=64;
 b.f8=0;
 b.mode=3;
 b.flag=1;
 b.f10=0;
 func_0201e5b8(&b);
 Task_Invoke(task);
 layers((volatile u32 *)0x04001000,12,1);
 func_ov004_021c9fcc(self+0x5f90,(int)data_ov004_02209dd0,2,0xc00,1);
 func_ov004_021d8648(data_ov004_022915e8);
 menu=&data_ov004_0220b500.head;
 if(menu->active==0) {
  int i;
  func_02001d0c(&data_02102c90,20,12);
  vram=(char *)func_0208de4c()+0x1e20;
  func_02094504(0,vram,0x1e00);
  for (i = 0; i < 4; i++) {
   const char *text = func_0202c0c0(i + 226);
   int x = (160 - func_020054a4(text, 12)) / 2;
   if (x <= 0) x = 0;
   func_02004f58(&data_02102c90, text, vram, x + 1, 3 + 26 * i, 12);
  }
  func_02001e94((Dims02001e94 *)&data_02102c90,(u16 *)(func_0208e0a0()+0x20c),241,0);
 }
 menu->f234 =
 menu->f224 =
 menu->f228 =
 menu->f220 =
 menu->f22c =
 menu->f230 =
 menu->f238 = 0;
 menu->index=-1;
 func_ov004_021c9ef0(233);
 packet=2;
 func_02034888(3,&packet,2);
 if(((Counters *)self)->active) {
  if(data_02104f4c.flags&0x800000)return;
  func_02009758(43);
  data_02104f4c.flags|=0x800;
  data_02104f4c.flags|=0x800000;
  func_0208e2f4((u16 *)0x04001050,28,-16);
  func_0208c884((u16 *)0x0400106c,0);
  func_ov004_021d8798(data_ov004_022915e8,func_0202c0c0(232),1);
  func_02008888();
  func_ov004_021d8cd0(data_ov004_022915e8);
  func_0208c884((u16 *)0x0400106c,-16);
  *(volatile u16 *)0x04001050=0;
 } else func_ov004_021d8798(data_ov004_022915e8,func_0202c0c0(223),0);
}
