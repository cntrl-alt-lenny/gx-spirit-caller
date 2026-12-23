#include "../game/ov004_core.h"
#include <nitro/g3.h>
#include <nitro/gx.h>
#include <nitro/mi.h>
#include <nnsys/fnd.h>
#include <nnsys/gfd.h>

typedef struct { void *vtable; int a,b,state; } Object;
typedef struct { char pad[0x54]; } state_0208205c_t;
typedef struct { char pad[0x18]; unsigned char f_18; } state_0208539c_t;
typedef struct { char pad[0x18]; unsigned char f_18; } state_020853dc_t;
typedef struct { char pad[0xc]; u16 h_c; } state_chain_t;
extern int func_0208ce70(void),func_0208ce5c(void),func_0208ce38(void),func_0208ce14(void),func_0208ce00(void),func_0208cdec(void);
extern void GX_SetBankForBGExtPltt(int),GX_SetBankForTex(int),GX_SetBankForTexPltt(int);
extern void OS_InitTick(void),NNS_G3dGlbInit(void);
extern void G3i_OrthoW_(int,int,int,int,int,int,int,int,int *);
extern void NNS_G3dGlbMaterialColorDiffAmb(int,int,int),NNS_G3dGlbMaterialColorSpecEmi(int,int,int);
extern void NNS_G3dGlbLightVector(unsigned int,int,int,int);
extern void NNS_G3dGlbLightColor(unsigned int,unsigned int);
extern void SetPackedField9C(int,int,int,int,int,int);
extern void NNS_G3dGlbFlushP(void),NNS_G3dGeFlushBuffer(void);
extern int func_ov000_021aad54(int);
extern void *NNS_G3dGetMdlSet(state_chain_t *);
extern void NNS_G3dRenderObjInit(state_0208205c_t *,int);
extern void func_020852b4(state_0208539c_t *,int);
extern void func_020852f4(state_020853dc_t *,int);
/* Caller supplies no arguments to this forwarding thunk. */
extern int func_02021ad4();
extern int func_02021010(void);
extern void func_02001ba8(u16 *,u16,u16);
extern void func_0202c8f4(int,int),func_0202c96c(int),func_ov004_021d0088(int);
extern char data_02104e3c[],data_ov004_02209b80[];
typedef struct { char pad[0xfc]; u32 flags; } RenderState;
extern RenderState data_021a17d8;
extern int data_021a17e0[];
static inline void setBg1Priority(int priority) {
    *(volatile u16 *)0x0400000a = (u16)((*(volatile u16 *)0x0400000a & ~3) | priority);
}
static inline void setBg2Priority(int priority) {
    *(volatile u16 *)0x0400000c = (u16)((*(volatile u16 *)0x0400000c & ~3) | priority);
}
static inline void setBg1Control(int size, int color, int screen, int tiles) {
    *(volatile u16 *)0x0400000a = (u16)((*(volatile u16 *)0x0400000a & 0x43) | (size << 14) | (color << 7) | (screen << 8) | (tiles << 2));
}
static inline void setBg2Control(int size, int color, int screen, int tiles) {
    *(volatile u16 *)0x0400000c = (u16)((*(volatile u16 *)0x0400000c & 0x43) | (size << 14) | (color << 7) | (screen << 8) | (tiles << 2));
}

void func_ov004_021cfd28(void) {
    u16 colors[16];
    char *p;
    u32 slot, slot2;

    func_0208ce70(); func_0208ce5c(); func_0208ce38(); func_0208ce14(); func_0208ce00(); func_0208cdec();
    GX_SetBankForBG(0x10); GX_SetBankForBGExtPltt(0x40); GX_SetBankForTex(3); GX_SetBankForTexPltt(0x20);
    GX_SetGraphicsMode(1,0,1);
    *(volatile u16 *)0x04000060 &= 0xffffcffd;
    *(volatile u16 *)0x04000060 = (*(volatile u16 *)0x04000060 & ~0x3000) | 0x10;
    *(volatile u16 *)0x04000060 &= 0xcffb;
    *(volatile u16 *)0x04000060 = (*(volatile u16 *)0x04000060 & ~0x3000) | 8;
    *(volatile u32 *)0x04000540 = 2;
    *(volatile u32 *)0x04000580 = 0xbfff0000;
    G3X_SetClearColor(0,0,0x7fff,0x3f,0);
    NNS_FndInitAllocatorForExpHeap((Object *)&data_ov004_0220b2a0.heap,*(int *)(data_02104e3c+0x1c),4);
    NNS_GfdInitFrmTexVramManager(2,1); NNS_GfdInitFrmPlttVramManager(0x4000,1);
    OS_InitTick(); NNS_G3dGlbInit();
    G3i_OrthoW_(0,0xc0000,0,0x100000,-0x400000,0x400000,0x400000,0,data_021a17e0);
    data_021a17d8.flags &= ~0x50;
    NNS_G3dGlbMaterialColorDiffAmb(0x7fff,0x7fff,1); NNS_G3dGlbMaterialColorSpecEmi(0x4210,0,0);
    NNS_G3dGlbLightVector(0,0,0,-0x1000); NNS_G3dGlbLightColor(0,0x7fff);
    NNS_G3dGlbLightVector(1,0x93d,-0x93d,-0x93d); NNS_G3dGlbLightColor(1,0x318c);
    NNS_G3dGlbLightVector(2,-0x93d,-0x93d,-0x93d); NNS_G3dGlbLightColor(2,0x318c);
    SetPackedField9C(7,0,2,0,0x1f,0x800);
    NNS_G3dGlbFlushP(); NNS_G3dGeFlushBuffer();
    *(volatile u16 *)0x04000008 = (*(volatile u16 *)0x04000008 & ~3) | 2;
    slot = (u32)&data_ov004_0220b2a0.model;
    *(int *)slot = func_ov000_021aad54((int)data_ov004_02209b80);
    p = NNS_G3dGetMdlSet((state_chain_t *)*(int *)slot);
    slot2 = (u32)&data_ov004_0220b2a0.modelData;
    *(char **)slot2 = p + *(int *)(p + *(u16 *)(p+0xe) + 0xc);
    NNS_G3dRenderObjInit((state_0208205c_t *)data_ov004_0220b2a0.modelState,(int)*(char **)slot2);
    func_020852b4((state_0208539c_t *)*(char **)slot2,3);
    func_020852f4((state_020853dc_t *)*(char **)slot2,3);
    *(volatile u32 *)0x04000000 = (*(volatile u32 *)0x04000000 & ~0x1f00) | 0x300;
    func_02021ad4();
    *(volatile u32 *)0x04000540 = 2;
    func_02021010();
    setBg1Priority(0);
    setBg1Control(0, 0, 14, 0);
    setBg2Priority(0);
    setBg2Control(0, 0, 15, 0);
    func_02001ba8(colors,0x3860,0x779b);
    MIi_CpuCopyFast((int *)colors,(int *)0x050001e0,0x20);
    GX_DispOn();
    *(volatile u32 *)0x04001000 |= 0x10000;
    func_0202c8f4(1,2); func_0202c96c(1); func_ov004_021d0088(0);
}
