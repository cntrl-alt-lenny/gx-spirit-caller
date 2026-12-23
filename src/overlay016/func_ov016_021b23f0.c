#include <nitro/g2.h>
#include <nitro/gx.h>
#include <nitro/mi.h>

typedef unsigned short u16;
typedef unsigned int u32;
typedef struct { char pad0[12]; u32 value; char pad10[56]; int active; char pad4c[8]; } Entry;
extern Entry data_ov016_021b9784[];
extern char data_ov016_021b9748[], data_ov016_021bab44[];
typedef struct { u32 first; u32 mode:3; u32 rest:29; } Settings;
extern Settings data_02104f4c;
extern int func_020092e0(Entry *p);
extern int func_ov016_021b23b4(void);
extern void func_0200592c(void);
extern int func_0208cc90(void);
extern void func_0208e2f4(u16 *, int, int);
extern void func_0201d5c0(int, int);
extern void func_02005bfc(int);
extern void func_02005ee0(void);
extern int func_0202adf8(int);
extern void func_0202ae1c(int);
extern void func_0202c070(int);
extern void func_02001a34(int);
extern void func_02001d68(int);
extern void func_ov016_021b2b2c(void *);
#define R16(a) (*(u16 *)(a))
#define R32(a) (*(u32 *)(a))
int func_ov016_021b23f0(void) {
 func_020092e0(data_ov016_021b9784);
 func_ov016_021b23b4();
 MIi_CpuClearFast(0xc0,(void *)0x07000000,0x400);
 MIi_CpuClearFast(0xc0,(void *)0x07000400,0x400);
 MIi_CpuClearFast(0,(void *)0x05000000,0x400);
 MIi_CpuClearFast(0,(void *)0x05000400,0x400);
 func_0200592c();
 GX_SetBankForLCDC(0x1ff);
 MIi_CpuClearFast(0,(void *)0x06800000,0xa4000);
 func_0208cc90();
 R16(0x04000050)=0;
 R16(0x04001050)=0;
 G2x_SetBlendAlpha_((int *)0x04000050,0,0,0,0);
 G2x_SetBlendAlpha_((int *)0x04001050,0,0,0,0);
 func_0208e2f4((volatile u16 *)0x04000050,0,0);
 func_0208e2f4((volatile u16 *)0x04001050,0,0);
 R16(0x04000304)|=0x8000;
 GX_SetGraphicsMode(1,0,0);
 GX_SetBankForBG(1);
 GX_SetBankForBGExtPltt(0x10);
 GX_SetBankForOBJ(2);
 GX_SetBankForOBJExtPltt(0x20);
 R32(0x04000000)=(R32(0x04000000)&0xffcfffef)|0x200010;
 func_0201d5c0(4,2);
 R16(0x0400000e)=(R16(0x0400000e)&0x43)|0x84;
 R16(0x0400000c)=(R16(0x0400000c)&0x43)|0x4384;
 R16(0x0400000a)=(R16(0x0400000a)&0x43)|0x4104;
 R16(0x04000008)=(R16(0x04000008)&0x43)|0x504;
 GXS_SetGraphicsMode(0);
 GX_SetBankForSubBG(4);
 GX_SetBankForSubBGExtPltt(0x80);
 GX_SetBankForSubOBJ(8);
 GX_SetBankForSubOBJExtPltt(0x100);
 R32(0x04001000)=(R32(0x04001000)&0xffcfffef)|0x200010;
 func_0201d5c0(9,2);
 R16(0x0400100e)=(R16(0x0400100e)&0x43)|0x484;
 R16(0x0400100c)=(R16(0x0400100c)&0x43)|0x504;
 R16(0x0400100a)=(R16(0x0400100a)&0x43)|0x8004;
 R16(0x04001008)=(R16(0x04001008)&0x43)|0x8204;
 func_02005bfc(3);
 func_02005ee0();
 func_0202adf8((int)data_ov016_021b9748);
 func_0202ae1c(data_02104f4c.mode);
 func_0202c070(data_02104f4c.mode);
 func_02001a34(6);
 func_02001d68(data_02104f4c.mode);
 func_ov016_021b2b2c(data_ov016_021bab44);
 R16(0x0400000e)=(R16(0x0400000e)&~3)|3;
 R16(0x0400000c)=(R16(0x0400000c)&~3)|2;
 R16(0x0400000a)=(R16(0x0400000a)&~3)|1;
 R16(0x04000008)=R16(0x04000008)&~3;
 R16(0x0400100e)=(R16(0x0400100e)&~3)|3;
 R16(0x0400100c)=(R16(0x0400100c)&~3)|2;
 R16(0x0400100a)=(R16(0x0400100a)&~3)|1;
 R16(0x04001008)=R16(0x04001008)&~3;
 return 1;
}

