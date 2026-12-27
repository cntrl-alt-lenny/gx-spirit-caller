typedef unsigned int u32;
typedef unsigned long long u64;

extern void *Wifi_GetLinkTask(void);
extern void *func_02031d80(u32, u32, u32);
extern void func_02034754(void *self, u32);
extern u64 Task_ScheduleNode(void *node, u64 flags, void (*on_run)(void *), void (*check)(void));
extern void Task_EndNode(void *node);
extern int func_020345c0(void *);
extern void func_02034548(void *self);
extern void func_02034574(void);

u64 func_0203467c(void)
{
    unsigned int address;
    u64 result;
    void *found;

    found = Wifi_GetLinkTask();
    if (found != 0)
        return *(u64 *)((char *)found + 0x10);

    address = (unsigned int)func_02031d80(0x48C, 0x200000, 0x05000000);
    if (address != 0) {
        func_02034754((void *)address, 0x48C);
        result = Task_ScheduleNode((void *)address, 0x0500000000200000ULL,
                               func_02034548, func_02034574);
        if (result == 0 || func_020345c0((void *)address) < 0) {
            Task_EndNode((void *)address);
            result = 0;
        }
    } else {
        result = 0;
    }
    return result;
}
