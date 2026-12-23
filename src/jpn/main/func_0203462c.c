typedef unsigned int u32;
typedef unsigned long long u64;

extern void *func_02034134(void);
extern void *func_02031d2c(u32, u32, u32);
extern void func_02034704(void *, u32);
extern u64 func_02031bc8(void *, u32, u32, void (*)(void *), void (*)(void));
extern void func_02031cb8(void *);
extern int func_02034570(void *);
extern void func_020344f8(void *);
extern void func_02034524(void);

u64 func_0203462c(void)
{
    unsigned int address;
    u64 result;
    void *found;

    found = func_02034134();
    if (found != 0)
        return *(u64 *)((char *)found + 0x10);

    address = (unsigned int)func_02031d2c(0x48C, 0x200000, 0x05000000);
    if (address != 0) {
        func_02034704((void *)address, 0x48C);
        result = func_02031bc8((void *)address, 0x200000, 0x05000000,
                               func_020344f8, func_02034524);
        if (result == 0 || func_02034570((void *)address) < 0) {
            func_02031cb8((void *)address);
            result = 0;
        }
    } else {
        result = 0;
    }
    return result;
}
