typedef unsigned short u16;
typedef unsigned int u32;
typedef struct Block Block;

#define REG_IME (*(volatile u16 *)0x04000208)
#define REG_DB_DISPCNT (*(volatile u32 *)0x04001000)

extern int data_ov004_02293b34;

extern void func_0208c98c(void);
extern u32 func_020931e8(void);
extern u32 func_0209361c(void);
extern void func_02093bfc(void);
extern int func_0208c9d4(int enable);
extern void func_0208c840(void);
extern void FS_Init(u32 default_dma_no);
extern void func_0209a4a4(void);
extern void func_0209bcdc(void);
extern void func_ov004_02200980(void);
extern void func_ov004_021ffa18(int);
extern void func_ov004_02200184(void);
extern void func_ov004_02200c90(void);
extern void func_ov004_021fdfc8(void);
extern void func_ov004_02200090(void);
extern void func_ov004_021fed5c(void);
extern Block *func_ov004_021ff9a0(int size, int align);
extern int func_020448d8(Block *self);
extern void func_ov004_021ff92c(Block **ptr);

void func_ov004_021e7cdc(void)
{
    Block *block;
    u16 ime = REG_IME;

    REG_IME = 0;
    func_0208c98c();
    REG_DB_DISPCNT &= ~0x10000;
    if (!func_020931e8()) {
        func_02093bfc();
    }
    if (!func_0209361c()) {
        func_02093bfc();
    }
    func_0208c9d4(0);
    func_0208c840();
    FS_Init(-1);
    func_0209a4a4();
    func_0209bcdc();
    func_0208c98c();
    REG_DB_DISPCNT &= ~0x10000;
    func_ov004_02200980();
    func_ov004_021ffa18(data_ov004_02293b34);
    func_ov004_02200184();
    func_ov004_02200c90();
    func_ov004_021fdfc8();
    func_ov004_02200090();
    func_ov004_021fed5c();
    block = func_ov004_021ff9a0(0x700, 0x20);
    func_020448d8(block);
    func_ov004_021ff92c(&block);
}
