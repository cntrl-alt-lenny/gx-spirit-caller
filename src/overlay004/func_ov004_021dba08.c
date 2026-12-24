#include <nitro/gx.h>
#include <nitro/mi.h>

typedef unsigned short u16;
typedef unsigned int u32;
extern void func_0200592c(void);
extern void func_0200197c(int, int, int);
extern void func_02001d68(int);
extern int func_0202adf8(int);
extern int func_ov004_021d8648(char *);
extern void func_0208e2f4(u16 *, int, int);
extern char *func_0202c0c0(int id);
extern void func_ov004_021d8798(void *, char *, int);
extern int func_02008888(void);
extern void func_ov004_021d8cd0(void *);
extern void func_0200a9dc(void);
extern void func_02006314(void);
extern void func_02045618(void);
extern void *Task_PostLocked(int size, int align, int flags);
extern void func_020458d8(int);
extern int func_ov004_021e7e30(int, int, int);
extern void Task_InvokeLocked(void *);
extern void func_020062cc(void);
extern void func_0200a994(void);
extern void func_02093820(void);
extern char data_ov004_0220b500[];
extern char data_ov004_0221159c[];
typedef struct { u32 word0; unsigned int mode : 3; unsigned int rest : 29; } Settings;
extern Settings data_02104f4c;
extern char data_ov004_022915a0[];
extern char data_ov004_022915e8[];
extern int data_021040ac[];
int func_ov004_021dba08(void) {
    int flags;
    int mode;
    int task;
    MI_CpuFill8(data_ov004_0220b500, 0, 0x609c);
    *(int *)(data_ov004_0220b500 + 0x5c) = 16;
    GXx_SetMasterBrightness_((u16 *)0x0400006c, -*(int *)(data_ov004_0220b500 + 0x5c));
    GXx_SetMasterBrightness_((u16 *)0x0400106c, -*(int *)(data_ov004_0220b500 + 0x5c));
    *(volatile u16 *)0x04000304 |= 0x8000;
    func_0200592c();
    MIi_CpuClearFast(0, (void *)0x05000400, 0x400);
    *(volatile u32 *)0x04001000 &= ~0x1f00;
    *(volatile u32 *)0x04001000 &= ~0xe000;
    func_0200197c(4, (int)data_ov004_0221159c, 0x80000);
    func_02001d68(data_02104f4c.mode);
    func_0202adf8((int)data_ov004_022915a0);
    GX_SetBankForSubBG(4);
    GX_SetBankForSubOBJ(8);
    GX_SetBankForSubBGExtPltt(0x80);
    GX_SetBankForSubOBJExtPltt(0x100);
    GXS_SetGraphicsMode(0);
    *(volatile u32 *)0x04001000 |= 0x10000;
    func_ov004_021d8648(data_ov004_022915e8);
    func_0208e2f4((volatile u16 *)0x04001050, 0x1c, -16);
    GXx_SetMasterBrightness_((u16 *)0x0400106c, 0);
    func_ov004_021d8798(data_ov004_022915e8, func_0202c0c0(0xe8), 1);
    func_02008888();
    func_ov004_021d8cd0(data_ov004_022915e8);
    func_0200a9dc();
    func_02006314();
    func_02045618();
    flags = 1;
    mode = 1;
    task = Task_PostLocked(0x40000, 4, 0);
    func_020458d8(2);
    switch (data_021040ac[13]) {
    case 0: flags = 0x10; break;
    case 1: flags = 0x20; break;
    case 2: flags = 0; break;
    }
    switch (data_02104f4c.mode) {
    case 0: mode = 0; break;
    case 1: mode = 1; break;
    case 2: mode = 3; break;
    case 3: mode = 2; break;
    case 4: mode = 4; break;
    case 5: mode = 5; break;
    }
    if (mode == 0) flags = 0x10;
    else if (flags == 0x10) flags = 0;
    func_ov004_021e7e30(task, mode, flags);
    Task_InvokeLocked((void *)task);
    func_020062cc();
    func_0200a994();
    func_02093820();
    GX_DispOn();
    *(volatile u32 *)0x04001000 |= 0x10000;
    return 1;
}


