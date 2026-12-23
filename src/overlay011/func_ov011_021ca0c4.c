#include <nitro/g3.h>
#include <nitro/gx.h>
#include <nitro/mi.h>
#include <nnsys/fnd.h>
#include <nnsys/g3d_glb.h>
#include <nnsys/gfd.h>

typedef unsigned int u32;
typedef unsigned short u16;
typedef struct { void *vtable; int a, b, state; } Object;
/* Fill32 has an assembly definition; these are its actual arguments. */
extern void func_0200592c(void);
extern void func_02005bfc(int flags);
extern void func_0201d5c0(int arg0, int arg1);
extern int func_0208cc90(void);
extern void func_ov000_021aae54(void);
extern void func_ov000_021ab21c(void);
extern void func_ov000_021ab4bc(int idx,int val);
extern void func_ov000_021ab6ec(int a,int b);
extern void func_ov000_021af4bc(void);
extern void func_ov011_021ceebc(void);
extern char data_ov011_021d403c[];
extern char data_ov011_021d4000[];
extern Object data_ov011_021d40ac;
extern int data_02104f1c[];
int func_ov011_021ca0c4(void) {
    Fill32(0,data_ov011_021d403c,0x624);
    func_0200592c();
    GX_SetBankForLCDC(0x1ff);
    MIi_CpuClearFast(0,(void *)0x6800000,0xa4000);
    func_0208cc90();
    MIi_CpuClearFast(0xc0,(void *)0x7000000,0x400);
    MIi_CpuClearFast(0,(void *)0x5000000,0x400);
    func_ov000_021ab21c();
    G3X_InitMtxStack();
    GX_SetBankForBG(1);
    GX_SetBankForBGExtPltt(0x40);
    GX_SetBankForOBJ(2);
    GX_SetBankForOBJExtPltt(0x20);
    GX_SetGraphicsMode(1,3,0);
    func_ov000_021ab4bc(0,0x1a);
    *(volatile u16 *)0x4000060 &= 0xffffcffd;
    *(volatile u16 *)0x4000060 = (*(volatile u16 *)0x4000060 & ~0x3000) | 0x10;
    *(volatile u16 *)0x4000060 &= 0xcffb;
    *(volatile u16 *)0x4000060 = (*(volatile u16 *)0x4000060 & ~0x3000) | 8;
    *(volatile u32 *)0x4000540 = 2;
    G3X_SetClearColor(0,0x1f,0x7fff,0x3f,0);
    *(volatile u32 *)0x4000580 = 0xbfff0000;
    NNS_FndInitAllocatorForExpHeap(&data_ov011_021d40ac,data_02104f1c[7],4);
    NNS_GfdInitFrmTexVramManager(2,1);
    NNS_GfdInitFrmPlttVramManager(0x10000,1);
    GX_SetBankForSubBG(4);
    GX_SetBankForSubOBJ(8);
    GX_SetBankForSubBGExtPltt(0x80);
    GX_SetBankForSubOBJExtPltt(0x100);
    GXS_SetGraphicsMode(0);
    func_ov000_021ab4bc(1,0x11);
    *(volatile u16 *)0x4000304 &= ~0x8000;
    *(volatile u32 *)0x4000000 = (*(volatile u32 *)0x4000000 & 0xffcfffef) | 0x200010;
    *(volatile u32 *)0x4001000 = (*(volatile u32 *)0x4001000 & 0xffcfffef) | 0x200010;
    func_0201d5c0(4,2);
    func_0201d5c0(9,2);
    func_ov000_021af4bc();
    func_ov000_021aae54();
    func_02005bfc(1);
    func_02005bfc(2);
    NNS_G3dGlbInit();
    *(u32 *)(data_ov011_021d4000+0x2bc) = (*(u32 *)(data_ov011_021d4000+0x2bc)&~0xff)|0xff;
    *(int *)(data_ov011_021d4000+0x238)=0;
    *(int *)(data_ov011_021d4000+0x23c)=0x19000;
    *(u32 *)(data_ov011_021d4000+0x2a4) = (*(u32 *)(data_ov011_021d4000+0x2a4)&~0x1e00)|0x200;
    func_ov011_021ceebc();
    func_ov000_021ab6ec(0,0);
    return 1;
}

