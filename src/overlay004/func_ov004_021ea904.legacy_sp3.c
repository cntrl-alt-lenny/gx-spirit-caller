typedef unsigned short u16;

#define REG_BG0CNT (*(volatile u16 *)0x04000008)
#define REG_BG1CNT (*(volatile u16 *)0x0400000a)
#define REG_BG2CNT (*(volatile u16 *)0x0400000c)
#define REG_DB_BG0CNT (*(volatile u16 *)0x04001008)
#define REG_DB_BG1CNT (*(volatile u16 *)0x0400100a)

void func_ov004_021ea904(void) {
    REG_DB_BG0CNT = (REG_DB_BG0CNT & ~3) | 3;
    REG_DB_BG1CNT = (REG_DB_BG1CNT & ~3) | 3;
    REG_BG0CNT = (REG_BG0CNT & ~3) | 3;
    REG_BG1CNT = (REG_BG1CNT & ~3) | 3;
    REG_BG2CNT = (REG_BG2CNT & ~3) | 3;
}
