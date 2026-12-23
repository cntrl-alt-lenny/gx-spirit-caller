#include <nitro/mi.h>
#include <nitro/g2.h>

typedef unsigned short u16;
typedef unsigned int u32;
typedef struct {
 unsigned int a,b; unsigned char _pad8[0x14];
 struct { unsigned int low8:8; unsigned int:24; };
 unsigned char _pad20[4];
 struct { unsigned int:17; unsigned int mid4:4; unsigned int:11; };
} state_t;
typedef struct {
 void *task; char pad4[8]; int size; short p10; u16 p12;
 unsigned short mode:4, flag:1, rest:11;
 unsigned short p16:15, high:1;
 unsigned int x:7,y:7,bank:3,tail:15;
 unsigned int a:8,b:8; int end[2];
} Obj;
extern void func_02001ba8(unsigned short *, unsigned short, unsigned short);
extern void func_02001cec(state_t *,int,int);
extern void func_0200506c(void *,char *,int,int,int,int);
extern int func_02005488(char *,int);
extern void func_020057e4(void (*callback)(void));
extern void *func_02006bf0(void *,int,int);
extern void Task_Invoke(void *);
extern int func_0201d428(Obj *);
extern int func_0201e564(Obj *);
extern char *func_0202c06c(int id);
extern void func_ov016_021b75ac(void);
extern void func_ov016_021b8234(char *,char *);
extern void func_ov016_021b8608(void *,void *);
extern int data_ov016_021bb050[];
extern char data_ov016_021b92bc[],data_ov016_021b92d8[];
typedef struct { char fields[0x54]; } Entry;
extern Entry data_ov016_021b9624[];
extern state_t data_02102bb0[];
extern struct { int pad; unsigned language:3; unsigned rest:29; } data_02104e6c;
extern int data_020b4634[];

static inline void FillMap(u16 *dst, u16 tile, int w, int h) {
 int row, col;
 for (row = 0; row < h; row++) {
  for (col = 0; col < w; col++) {
   dst[col] = tile;
   tile++;
  }
  dst += 32;
 }
}
static inline void FillMapPal(u16 *dst, u16 tile, int w, int h) {
 int row, col;
 for (row = 0; row < h; row++) {
  for (col = 0; col < w; col++) {
   dst[col] = tile | 0x1000;
   tile++;
  }
  dst += 32;
 }
}

int func_ov016_021b7660(char *self) {
 Entry *entry = &data_ov016_021b9624[*(int *)(self+0x1dc)];
 Obj obj;
 u16 colors[16];
 u16 *dst;
 int base, width;
 char *str;
 u16 n;
 int i;
 int col, row;
 u16 tile;
 int k;
 int map, text;
 u16 *p;
 for(i=0;i<5;i++) data_ov016_021bb050[i]=0;
 *(int *)(self+0x1f0)=0;
 *(volatile u16 *)0x0400000c=(*(volatile u16 *)0x0400000c & 0x43)|0x4384;
 func_0201d428(&obj);
 obj.task=func_02006bf0(data_ov016_021b92bc,4,0);
 obj.size=0x1ec0;
 obj.mode=2;
 obj.flag=1;
 obj.p10=0x600;
 obj.bank=2;
 obj.x=13;
 obj.y=3;
 func_0201e564(&obj);
 obj.high=1;
 obj.bank=7;
 obj.y=8;
 func_0201e564(&obj);
 obj.y=13;
 func_0201e564(&obj);
 Task_Invoke(obj.task);
 func_0201d428(&obj);
 obj.task=func_02006bf0(data_ov016_021b92d8,4,0);
 obj.x=17;
 obj.mode=2;
 obj.size=0x2b40;
 obj.bank=7;
 obj.flag=1;
 obj.p10=0x600;
 obj.y=18;
 func_0201e564(&obj);
 Task_Invoke(obj.task);
 for(k=0;k<3;k++) {
  switch(k) {
   case 0: map=0x6f; text=10; tile=0x1e0; break;
   case 1: map=0x10f; text=11; tile=0x1ec; break;
   case 2: map=0x1af; text=12; tile=0x1f8; break;
  }
  p=(u16 *)G2_GetBG1ScrPtr()+map;
  func_02001cec(data_02102bb0,6,2);
  MIi_CpuClearFast(0,G2_GetBG1CharPtr()+tile*32,0x180);
  str=func_0202c06c(text+0x6c2);
  func_0200506c(data_02102bb0,str,G2_GetBG1CharPtr()+tile*32,2,3,10);
  n=tile;
  for(row=0;row<2;row++) { for(col=0;col<6;col++) { p[col]=n|0x1000; n++; } p+=32; }
 }
#define PAL(W) FillMapPal(dst,n,W,2);
#define MAP(W) FillMap(dst,n,W,2);
 if(data_02104e6c.language == 0) {
  dst=(u16 *)((char *)G2_GetBG1ScrPtr()+0x4a4);
  func_02001cec(data_02102bb0,7,2);
  MIi_CpuClearFast(0,G2_GetBG1CharPtr()+0x4e80,0x1c0);
  str=func_0202c06c(0x6c6);
  func_0200506c(data_02102bb0,str,G2_GetBG1CharPtr()+0x4e80,4,4,10);
  n=0x274;
  PAL(7)
 } else {
  dst=(u16 *)((char *)G2_GetBG1ScrPtr()+0x49a);
  func_02001cec(data_02102bb0,13,2);
  MIi_CpuClearFast(0,G2_GetBG1CharPtr()+0x4e80,0x340);
  str=func_0202c06c(0x6c6);
  base=G2_GetBG1CharPtr();
  width=100-func_02005488(func_0202c06c(0x6c6),10);
  func_0200506c(data_02102bb0,str,base+0x4e80,width,4,10);
  n=0x274;
  PAL(13)
 }
 dst=(u16 *)((char *)G2_GetBG1ScrPtr()+0x4b4);
 n=0x2a8;
 MAP(4)
 if(data_02104e6c.language == 0) {
  dst=(u16 *)((char *)G2_GetBG1ScrPtr()+0x524);
  func_02001cec(data_02102bb0,7,2);
  MIi_CpuClearFast(0,G2_GetBG1CharPtr()+0x51c0,0x1c0);
  str=func_0202c06c(0x6c7);
  func_0200506c(data_02102bb0,str,G2_GetBG1CharPtr()+0x51c0,4,4,10);
  n=0x28e;
  PAL(7)
 } else {
  dst=(u16 *)((char *)G2_GetBG1ScrPtr()+0x51a);
  func_02001cec(data_02102bb0,13,2);
  MIi_CpuClearFast(0,G2_GetBG1CharPtr()+0x51c0,0x340);
  str=func_0202c06c(0x6c7);
  base=G2_GetBG1CharPtr();
  width=100-func_02005488(func_0202c06c(0x6c7),10);
  func_0200506c(data_02102bb0,str,base+0x51c0,width,4,10);
  n=0x28e;
  PAL(13)
 }
 dst=(u16 *)((char *)G2_GetBG1ScrPtr()+0x534);
 n=0x2b0;
 MAP(4)
 MIi_CpuCopyFast(data_020b4634,(int *)0x05000000,0x20);
 func_02001ba8(colors,0x3ff,0);
 MIi_CpuCopyFast((int *)colors,(int *)0x05000020,0x20);
 dst=(u16 *)((char *)G2_GetBG1ScrPtr()+0x160);
 n=0x204;
 MAP(16)
 dst=(u16 *)((char *)G2_GetBG1ScrPtr()+0x29a);
 n=0x224;
 MAP(20)
 dst=(u16 *)((char *)G2_GetBG1ScrPtr()+0x3da);
 n=0x24c;
 MAP(20)
 func_ov016_021b8608(self,entry);
 func_ov016_021b8234(self,(char *)entry);
 *(int *)(self+0x1e0)=-160;
 *(int *)(self+0x1e4)=96;
 *(int *)(self+0x1e8)=-216;
 *(int *)(self+0x1ec)=64;
 {
  u32 bits=(*(volatile u32 *)0x04000000 & 0x1f00)>>8;
  *(volatile u32 *)0x04000000=(*(volatile u32 *)0x04000000 & ~0x1f00)|((bits|0x16)<<8);
 }
 func_020057e4(func_ov016_021b75ac);
 return 1;
}
