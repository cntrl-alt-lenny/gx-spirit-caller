#include "../game/ov004_core.h"
#include <nitro/g2.h>
#include <nitro/gx.h>
#include <nitro/mi.h>

typedef unsigned long long u64;
extern char data_ov004_0221133c[], data_ov004_02291340[], data_ov004_02291388[], data_02103fcc[], data_02104dcc[];
typedef struct { int f0; unsigned int mode:3; unsigned int rest:29; char pad8[0xa4c]; int a54; int a58; int a5c; int a60; } System;
extern System data_02104e6c;
extern void func_02005910(void);
extern int func_0208cba8(void);
extern void func_0200195c(int,int,int);
extern void func_02001d48(int);
extern int func_0202ada4(int);
extern void func_ov004_021ca418(void);
extern void GX_SetBankForSubBG(int),GX_SetBankForSubOBJ(int),GX_SetBankForSubBGExtPltt(int),GX_SetBankForSubOBJExtPltt(int);
extern void func_0201d56c(int,int);
extern void GX_DispOn(void),func_0201e78c(void);
extern void func_02005be0(int);
extern int func_020092c4(Ov004Record *);
extern void func_020057e4(void (*callback)(void));
extern void func_ov004_021d5c98(void);
extern int func_ov004_021d855c(char *);
extern u64 func_0203462c(void),func_ov004_021d5bf8(void);
extern void func_ov004_021d7824(void);
extern void func_0208e2f4(u16 *,int,int);
extern void *func_0201cfec(void);
extern char *func_0202c06c(int id);
extern void func_ov004_021d86ac(void *,char *,int);
extern int func_02009478(void *),func_02034734(void);
extern void func_0200886c(void),func_ov004_021d8be4(void *);
extern int func_02034768(void),func_ov004_021c9cbc(void);
extern void func_ov004_021d9204(void),func_ov004_021cddf0(int);
extern void *func_02032638(void);
typedef struct { char pad[0xeb4]; unsigned int flags; } obj_020338b8_t;
extern int func_02033868(obj_020338b8_t *);
#define I(p,o) (*(int *)((p)+(o)))
#define H(p,o) (*(u16 *)((p)+(o)))
#define R(a) (*(volatile u32 *)(a))
#define S(a) (*(volatile u16 *)(a))
int func_ov004_021d5cdc(void) {
    Ov004Scene *p = &data_ov004_0220b2a0;
    MI_CpuFill8(p,0,sizeof(Ov004Scene));
    p->unk40=1;
    p->fade=16;
    GXx_SetMasterBrightness_((u16 *)0x0400006c,-p->fade);
    GXx_SetMasterBrightness_((u16 *)0x0400106c,-p->fade);
    G2x_SetBlendAlpha_((int *)0x04000050,1,63,16,0);
    S(0x04001050)=0;
    S(0x04000304)|=0x8000;
    func_02005910();
    GX_SetBankForLCDC(0x1ff);
    MIi_CpuClearFast(0,(void *)0x06800000,0xa4000);
    func_0208cba8();
    MIi_CpuClearFast(0xc0,(void *)0x07000000,0x400);
    MIi_CpuClearFast(0xc0,(void *)0x07000400,0x400);
    MIi_CpuClearFast(0,(void *)0x05000000,0x400);
    MIi_CpuClearFast(0,(void *)0x05000400,0x400);
    R(0x04000000)&=~0x1f00;
    R(0x04001000)&=~0x1f00;
    R(0x04000000)&=~0xe000;
    R(0x04001000)&=~0xe000;
    GX_SetGraphicsMode(1,0,0);
    func_0200195c(4,(int)data_ov004_0221133c,0x80000);
    func_02001d48(data_02104e6c.mode);
    func_0202ada4((int)data_ov004_02291340);
    func_ov004_021ca418();
    GX_SetBankForSubBG(4);GX_SetBankForSubOBJ(8);GX_SetBankForSubBGExtPltt(0x80);GX_SetBankForSubOBJExtPltt(0x100);GXS_SetGraphicsMode(0);
    R(0x04001000)=(R(0x04001000)&0xffcfffef)|0x200010;
    func_0201d56c(9,2);
    { u32 bits=(R(0x04001000)&0x1f00)>>8; R(0x04001000)=(R(0x04001000)&~0x1f00)|((bits|16)<<8); }
    GX_DispOn();
    R(0x04001000)|=0x10000;
    func_0201e78c();func_02005be0(1);func_02005be0(2);
    func_020092c4(data_ov004_0220b2a0.records);
    func_020057e4(func_ov004_021d5c98);
    func_ov004_021d855c(data_ov004_02291388);
    func_0203462c();func_ov004_021d5bf8();
    p->screen=1; p->nextScreen=1;
    func_ov004_021d7824();
    func_0208e2f4((u16 *)0x04001050,28,-16);
    GXx_SetMasterBrightness_((u16 *)0x0400106c,0);
    switch ((int)func_0201cfec()) {
    case 0: I(data_02103fcc,0xbac)=-1; break;
    case 1: case 2:
        func_ov004_021d86ac(data_ov004_02291388,func_0202c06c(0xe8),1);
        { int n=I(data_02103fcc,0xbac);
          if(n>=0) {
            switch(I(data_02103fcc,0xb9c)) {
            case 1: p->records[n].wins++; break;
            case 2: p->records[n].losses++; break;
            case 3: p->records[n].draws++; break;
            }
            func_02009478(p->records);
          }
        }
        if(func_02034734()==2 && I(data_02103fcc,0xbac)<0) {
            data_02104e6c.a5c+=H(data_02104dcc,0x68);
            data_02104e6c.a54+=H(data_02104dcc,0x6a);
            data_02104e6c.a60+=H(data_02104dcc,0x6c);
            H(data_02104dcc,0x68)=0; H(data_02104dcc,0x6a)=0; H(data_02104dcc,0x6c)=0;
        }
        func_0200886c();func_ov004_021d8be4(data_ov004_02291388);break;
    case 3: case 6:
        func_ov004_021d86ac(data_ov004_02291388,func_0202c06c(0xe8),1);
        func_0200886c();func_ov004_021d8be4(data_ov004_02291388);break;
    case 4: case 5: break;
    }
    GXx_SetMasterBrightness_((u16 *)0x0400106c,-p->fade);
    S(0x04001050)=0;
    if(func_02034768()!=0) {
        if(I(data_02103fcc,0xbac)>=0) {
            p->screen=2;p->nextScreen=2;
            func_ov004_021d9204();
            if(func_ov004_021c9cbc()!=0) p->step=2;
        } else if(func_ov004_021c9cbc()!=0) {
            p->step=1;func_ov004_021cddf0(0);
        } else {
            func_02033868(func_02032638());
        }
    } else if(I(data_02103fcc,0xb9c)==0) {
        int mode=(int)func_0201cfec();
        switch(mode) { case 1: case 2: func_ov004_021d86ac(data_ov004_02291388,func_0202c06c(0x674),0x12); break; }
    }
    return 1;
}
