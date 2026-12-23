typedef unsigned short u16;
typedef unsigned int u32;
extern u16 data_021023b8;
extern u16 data_021a6220;
#define REG_DISPCNT (*(volatile u32 *)0x04000000)

void func_0208c858(void)
{
    u16 mode = data_021a6220;
    u32 m;
    data_021023b8 = 1;
    m = mode;
    if (m != 0) {
        u32 cnt = REG_DISPCNT;
        cnt &= ~0x30000;
        REG_DISPCNT = cnt | (m << 16);
    } else {
        REG_DISPCNT |= 0x10000;
    }
}
