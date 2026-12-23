/* Read `count` bytes at `offset` past the file's start straight from the card, on the DMA channel
 * in data_0219b318 (nothing else names that variable, so it stays 0): take a card lock, drop the
 * buffer from the data cache, read, and give the lock back.
 * Answers 0 when no lock id is free. */
typedef unsigned int u32;
typedef unsigned short u16;

extern u32 data_0219b318;
extern int func_02090868(void);
extern void func_020908c0(u16 lockId);
extern void func_02092904(void *start, u32 size);
extern void func_0209bff4(u16 lockId);
extern void func_0209c014(u16 lockId);
extern void func_0209cb68(u32 dmaNo, u32 src, void *dest, u32 size, void (*callback)(void *), void *arg, int async);

int func_01ff8000(int *pos, int offset, void *buf, int count) {
    int lockId = func_02090868();

    if (lockId < 0)
        return 0;
    func_02092904(buf, count);
    func_0209c014(lockId);
    func_0209cb68(data_0219b318, *pos + offset, buf, count, 0, 0, 0);
    func_0209bff4(lockId);
    func_020908c0(lockId);
    return 1;
}
