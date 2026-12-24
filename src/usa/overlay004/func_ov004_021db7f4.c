#include <nitro/gx.h>
#include <nitro/mi.h>

typedef unsigned short u16;
typedef unsigned int u32;
extern void func_02005910(void);
extern void func_0200195c(int, int, int);
extern void func_02001d48(int);
extern int func_0202ada4(int);
extern int func_ov004_021d855c(char *);
extern void func_0208e2f4(u16 *, int, int);
extern char *func_0202c06c(int id);
extern void func_ov004_021d86ac(void *, char *, int);
extern int func_0200886c(void);
extern void func_ov004_021d8be4(void *);
extern void func_0200a9c0(void);
extern void func_020062f8(void);
extern void func_02045570(void);
extern void *Task_PostLocked(int size, int align, int flags);
extern void func_02045830(int);
extern int func_ov004_021e7c1c(int, int, int);
extern void Task_InvokeLocked(void *);
extern void func_020062b0(void);
extern void func_0200a978(void);
extern void func_0209372c(void);
extern char data_ov004_0220b2a0[];
extern char data_ov004_0221133c[];
typedef struct { u32 word0; unsigned int mode : 3; unsigned int rest : 29; } Settings;
extern Settings data_02104e6c;
extern char data_ov004_02291340[];
extern char data_ov004_02291388[];
extern int data_02103fcc[];
int func_ov004_021db7f4(void) {
    int flags;
    int mode;
    int task;
    MI_CpuFill8(data_ov004_0220b2a0, 0, 0x609c);
    *(int *)(data_ov004_0220b2a0 + 0x5c) = 16;
    GXx_SetMasterBrightness_((u16 *)0x0400006c, -*(int *)(data_ov004_0220b2a0 + 0x5c));
    GXx_SetMasterBrightness_((u16 *)0x0400106c, -*(int *)(data_ov004_0220b2a0 + 0x5c));
    *(volatile u16 *)0x04000304 |= 0x8000;
    func_02005910();
    MIi_CpuClearFast(0, (void *)0x05000400, 0x400);
    *(volatile u32 *)0x04001000 &= ~0x1f00;
    *(volatile u32 *)0x04001000 &= ~0xe000;
    func_0200195c(4, (int)data_ov004_0221133c, 0x80000);
    func_02001d48(data_02104e6c.mode);
    func_0202ada4((int)data_ov004_02291340);
    GX_SetBankForSubBG(4);
    GX_SetBankForSubOBJ(8);
    GX_SetBankForSubBGExtPltt(0x80);
    GX_SetBankForSubOBJExtPltt(0x100);
    GXS_SetGraphicsMode(0);
    *(volatile u32 *)0x04001000 |= 0x10000;
    func_ov004_021d855c(data_ov004_02291388);
    func_0208e2f4((volatile u16 *)0x04001050, 0x1c, -16);
    GXx_SetMasterBrightness_((u16 *)0x0400106c, 0);
    func_ov004_021d86ac(data_ov004_02291388, func_0202c06c(0xe8), 1);
    func_0200886c();
    func_ov004_021d8be4(data_ov004_02291388);
    func_0200a9c0();
    func_020062f8();
    func_02045570();
    flags = 1;
    mode = 1;
    task = Task_PostLocked(0x40000, 4, 0);
    func_02045830(2);
    switch (data_02103fcc[13]) {
    case 0: flags = 0x10; break;
    case 1: flags = 0x20; break;
    case 2: flags = 0; break;
    }
    switch (data_02104e6c.mode) {
    case 0: mode = 0; break;
    case 1: mode = 1; break;
    case 2: mode = 3; break;
    case 3: mode = 2; break;
    case 4: mode = 4; break;
    case 5: mode = 5; break;
    }
    if (mode == 0) flags = 0x10;
    else if (flags == 0x10) flags = 0;
    func_ov004_021e7c1c(task, mode, flags);
    Task_InvokeLocked((void *)task);
    func_020062b0();
    func_0200a978();
    func_0209372c();
    GX_DispOn();
    *(volatile u32 *)0x04001000 |= 0x10000;
    return 1;
}


