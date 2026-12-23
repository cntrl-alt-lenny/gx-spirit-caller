/* Read `count` bytes at `offset` past the file's start straight from the card, on the DMA channel
 * in data_0219b238 (nothing else names that variable, so it stays 0): take a card lock, drop the
 * buffer from the data cache, read, and give the lock back.
 * Answers 0 when no lock id is free. */
typedef unsigned int u32;
typedef unsigned short u16;

extern u32 data_0219b238;
extern int func_02090780(void);
extern void func_020907d8(u16 lockId);
extern void func_0209281c(void *start, u32 size);
extern void func_0209bf00(u16 lockId);
extern void func_0209bf20(u16 lockId);
extern void func_0209ca74(u32 dmaNo, u32 src, void *dest, u32 size, void (*callback)(void *), void *arg, int async);

int func_01ff8000(int *pos, int offset, void *buf, int count) {
    int lockId = func_02090780();

    if (lockId < 0)
        return 0;
    func_0209281c(buf, count);
    func_0209bf20(lockId);
    func_0209ca74(data_0219b238, *pos + offset, buf, count, 0, 0, 0);
    func_0209bf00(lockId);
    func_020907d8(lockId);
    return 1;
}
