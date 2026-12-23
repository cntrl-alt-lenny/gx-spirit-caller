#include "ov004_wifi.h"

typedef struct Block Block;

#define REG_IME (*(volatile u16 *)0x04000208)
#define REG_DB_DISPCNT (*(volatile u32 *)0x04001000)

extern int data_ov004_022938d4;

extern void func_0208c8a4(void);
extern u32 func_02093100(void);
extern u32 func_02093534(void);
extern int func_0208c8ec(int enable);
extern void func_0208c758();
extern void FS_Init(u32 default_dma_no);
extern void func_0209a3b0(void);
extern void func_0209bbe8(void);
extern int func_02044888(Block *self);

void func_ov004_021e7ac8(void)
{
    Block *block;
    u16 ime = REG_IME;

    REG_IME = 0;
    func_0208c8a4();
    REG_DB_DISPCNT &= ~0x10000;
    if (!func_02093100()) {
        func_02093b08();
    }
    if (!func_02093534()) {
        func_02093b08();
    }
    func_0208c8ec(0);
    func_0208c758();
    FS_Init(-1);
    func_0209a3b0();
    func_0209bbe8();
    func_0208c8a4();
    REG_DB_DISPCNT &= ~0x10000;
    func_ov004_02200720();
    func_ov004_021ff7b8((void *)data_ov004_022938d4);
    func_ov004_021fff24();
    func_ov004_02200a30();
    func_ov004_021fdd68();
    func_ov004_021ffe30();
    func_ov004_021feafc();
    block = func_ov004_021ff740(0x700, 0x20);
    func_02044888(block);
    func_ov004_021ff6cc(&block);
}
