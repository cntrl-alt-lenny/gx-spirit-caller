#include <nitro/mi.h>
#include <nitro/g2.h>

typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned long long u64;
typedef struct { void *task; int a4,a8,dest; u16 size,pad12; unsigned short mode:4; unsigned short flag:1; unsigned short rest:11; unsigned short f16:14; unsigned short f30:1; unsigned short f31:1; unsigned int low:7; unsigned int pos:7; unsigned int bank:3; unsigned int high:15; int a1c,a20; unsigned short x:8; unsigned short y:8; unsigned short w:8; unsigned short h:8; } Obj;
typedef struct { unsigned int a,b; char pad[0x14]; unsigned int low8:8; unsigned int :24; unsigned int spare; unsigned int :17; unsigned int mid4:4; unsigned int :11; } state_t;
typedef struct { int f0,f4,f8,fc; } Req;
typedef struct { int f0,f4; } Out;
typedef struct { char pad[0x1c]; void *value; int unused,arg; } Object;
extern void Palette_MakeGradient(u16 *,u16,u16);
extern void Text_InitArea(state_t *,int,int);
extern void Text_Draw(void *,char *,int,int,int,int);
extern void Text_DrawWithOutline(void *,char *,int,int,int,int);
extern int Text_GetWidth(char *,int);
extern void *File_Load(void *,int,int);
extern void Task_Invoke(void *);
extern int GraphicsLoad_Init(Obj *);
extern int GraphicsLoad_Run(Obj *);
extern void Sprite_DoNothing(void);
extern void SpriteSet_Load(int *,int *,int *,int,int,int,Req *,int,int,Out *);
extern char *GameText_Get(int id);
extern u64 DWC_CreateFriendKey(Object *);
extern u64 _ll_udiv(u64,u64);
extern u64 _ull_mod(u64,u64);
extern state_t gTextState[];
extern Object gSave_DwcUserData;
extern Req data_ov016_021b8ca8;
extern char data_ov016_021b90bc[],data_ov016_021b90d8[],data_ov016_021b90f8[],data_ov016_021b911c[],data_ov016_021b9138[],gOv016_CodeInput[];
int Ov016_OpenCodeInput(char *p) {
 Obj o;
 u16 palette[16];
 Req req;
 u16 *dst;
 int base,width;
 char *str;
 u16 tile;
 int i,j;
 int row,col;
 u16 *second;
 u64 value;
 MIi_CpuClearFast(0,(int)gOv016_CodeInput,0x40);
 *(int *)(p+0x1c)=3;
 *(volatile u16 *)0x0400000c=(*(volatile u16 *)0x0400000c & 0x43)|0x4384;
 GraphicsLoad_Init(&o);
 o.task=File_Load(data_ov016_021b90bc,4,0);
 o.mode=2; o.x=0; o.w=0x20; o.flag=1; o.bank=2; o.h=9; o.pos=4; o.y=0; o.dest=0x1ec0; o.size=0x200; o.f30=1;
 GraphicsLoad_Run(&o); Task_Invoke(o.task);
 GraphicsLoad_Init(&o);
 o.task=File_Load(data_ov016_021b90d8,4,0);
 o.mode=2; o.dest=0x4580; o.flag=1; o.bank=2; o.x=0; o.w=0x20; o.size=0x400; o.y=0; o.h=8; o.f30=1; o.pos=13;
 GraphicsLoad_Run(&o); Task_Invoke(o.task);
 MIi_CpuClearFast(0,G2_GetBG0CharPtr()+0x40,0x580);
 Text_InitArea(gTextState,0x16,2);
 str=GameText_Get(0x6ba); base=G2_GetBG0CharPtr();
 width=(0xb0-Text_GetWidth(GameText_Get(0x6ba),12))/2+1; Text_DrawWithOutline(gTextState,str,base+0x40,width,2,12);
 MIi_CpuClearFast(0,G2_GetBG1CharPtr()+0x6f40,0x780);
 Text_InitArea(gTextState,0x14,3);
 str=GameText_Get(0x6b6); base=G2_GetBG1CharPtr();
 Text_Draw(gTextState,str,base+0x6f40,2,6,12);
 dst=(u16 *)((char *)G2_GetBG1ScrPtr()+0x148); tile=0x37a;
 for(i=0;i<3;i++) { for(j=0;j<20;j++) { dst[j]=tile|0x4000; tile++; } dst+=32; }
 MIi_CpuClearFast(0,G2_GetBG1CharPtr()+0x76c0,0x500);
 Text_InitArea(gTextState,0x14,2);
 str=GameText_Get(0x6b7); Text_Draw(gTextState,str,G2_GetBG1CharPtr()+0x76c0,2,4,12);
 second=(u16 *)((char *)G2_GetBG1ScrPtr()+0x388); tile=0x3b6;
 for(row=0;row<2;row++) { for(col=0;col<20;col++) { second[col]=tile|0x5000; tile++; } second+=32; }
 Palette_MakeGradient(palette,0x7fff,0x50e3); MIi_CpuCopyFast((int *)palette,(int *)0x05000080,0x20);
 Palette_MakeGradient(palette,0x7fff,0x1438); MIi_CpuCopyFast((int *)palette,(int *)0x050000a0,0x20);
 *(volatile u16 *)0x0400100c=(*(volatile u16 *)0x0400100c & 0x43)|0x504;
 GraphicsLoad_Init(&o); o.task=File_Load(data_ov016_021b90f8,4,0); o.mode=7; o.dest=0x5700; o.size=0x20;
 GraphicsLoad_Run(&o); Task_Invoke(o.task);
 req=data_ov016_021b8ca8; Sprite_DoNothing();
 SpriteSet_Load((int *)(p+0x24),(int *)(p+0x28),(int *)(p+0x2c),0,0,1,&req,1,0x200,(Out *)(p+0x38));
 GraphicsLoad_Init(&o); o.task=File_Load(data_ov016_021b911c,4,0); o.mode=4; o.dest=0x4000; o.size=0;
 GraphicsLoad_Run(&o); Task_Invoke(o.task);
 GraphicsLoad_Init(&o); o.task=File_Load(data_ov016_021b9138,4,0); o.dest=0x15400; o.mode=9; o.flag=0; o.size=0x80;
 GraphicsLoad_Run(&o); Task_Invoke(o.task);
 value=DWC_CreateFriendKey(&gSave_DwcUserData);
 if(value) {
 int lo,hi;
 for(lo=0;lo<8;lo++) { *(u32 *)(p+4)|=(u32)_ull_mod(value,10)<<(lo*4); value=_ll_udiv(value,10); }
 for(hi=0;hi<4;hi++) { *(u32 *)(p+8)|=(u32)_ull_mod(value,10)<<(hi*4); value=_ll_udiv(value,10); }
 *(u32 *)(p+8)|=0xffff0000;
 } else { *(u32 *)(p+4)=-1; *(u32 *)(p+8)=-1; }
 *(u32 *)(p+12)=-1; *(u32 *)(p+16)=-1;
 { u32 layers=(*(volatile u32 *)0x04000000 & 0x1f00)>>8; *(volatile u32 *)0x04000000=(*(volatile u32 *)0x04000000 & ~0x1f00)|((layers|2)<<8); }
 return 1;
}
