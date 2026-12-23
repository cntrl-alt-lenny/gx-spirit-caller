typedef unsigned short u16;
typedef unsigned int u32;

#define DISPCNT (*(volatile u32 *)0x04000000)
#define BG0CNT (*(volatile u16 *)0x04000008)

static inline int GetScrOffset(void)
{
    return (DISPCNT & 0x38000000) >> 27;
}

void *G2_GetBG0ScrPtr(void)
{
    u16 v = BG0CNT;
    return (void *)(0x06000000 + 0x10000 * GetScrOffset() + (((v & 0x1f00) >> 8) << 11));
}
