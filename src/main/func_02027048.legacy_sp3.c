typedef unsigned short u16;
typedef struct Obj27144 {
    int field0;
    char _pad[0xda];
    u16 b0:1, b1:1, b2:1;
} Obj27144;
typedef struct { Obj27144 * base; int count; } Pool;
static inline int pool_count(void)
{
    extern Pool data_0219a924[];
    return data_0219a924[0].count;
}



extern int func_02027144(Obj27144 *p);
extern void Task_InvokeLocked(void *p);

int func_02027048(void)
{
    extern Pool data_0219a924[1];
    int count = pool_count();
    Pool *p = data_0219a924;
    int offset;
    int i = 0;
    if (count > 0) {
        offset = 0;
        do {
            if (*(int *)((unsigned long)p->base + offset) != 0) {
                func_02027144((Obj27144 *)((char *)p->base + offset));
            }
            i++;
            offset += 0xe0;
        } while (i < p->count);
    }
    if (p->base != 0) {
        Task_InvokeLocked(p->base);
        p->base = 0;
    }
    {
        u16 *palette = (u16 *)0x05000000;
        palette[0] = 0;
        palette[0x200] = 0;
    }
    return 1;
}
