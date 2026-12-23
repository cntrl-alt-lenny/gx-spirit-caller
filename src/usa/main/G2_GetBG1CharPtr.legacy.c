typedef unsigned short u16;
typedef unsigned int u32;

static inline u32 GetCharOffset(void)
{
    return (*(volatile u32 *)0x04000000 & 0x07000000) >> 24;
}

int G2_GetBG1CharPtr(void)
{
    int cnt = *(volatile u16 *)0x0400000a;
    return 0x06000000 + GetCharOffset() * 0x10000 + ((cnt & 0x3c) >> 2) * 0x4000;
}
