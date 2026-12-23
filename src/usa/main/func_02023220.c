/* func_02023220..func_020234a4: pool manager over data_0219a7fc.
 *
 * These functions share a file because the pool header is defined here, with
 * an initialiser. mwcc 2.0 then reads its fields through the section (.bss+0)
 * and forms its address through the symbol, so each function holds two pool
 * words for one address. An extern or tentative declaration merges them.
 */
typedef unsigned int u32;
typedef unsigned short u16;
typedef struct { void *vtable; int a, b, state; } Object;
typedef struct { int active; char rest[0xcc]; } Entry;
typedef struct { Entry *entries; int count; } Pool;
typedef struct { char pad[0x1c]; int context; } Manager;
extern Manager data_02104e3c;

extern void Fill32(int value, void *dest, unsigned int size);
extern void *Task_PostLocked(int arg0, int arg1, int arg2);
extern void *func_02010f68(int mode, int idx);
extern void func_0207ddc8(Object *object, int a, int b);
extern void func_0207e03c(unsigned int slots, int callbacks);
extern void func_0207e288(int size, int flag);
extern void func_020851e4(void);
extern void func_0208c79c(unsigned short *a0, int a1);
extern void func_0208c7c8(unsigned int v);
extern void func_0208c7e4(u32 a, u32 b, u32 c);
extern void func_0208e3e8(int arg);
extern void func_0208e504(int a0, int a1, short a2, int a3, int a4);
extern void func_0208e5c4(int a, int b, int c, short d);
extern void func_0208e6c4(void);
extern void func_0208e830(void);
extern int func_02023d34(Entry *o);
extern void Task_InvokeLocked(void *p);

Pool data_0219a7fc = {0};

int func_02023220(int count) {
    Pool *pool = &data_0219a7fc;
    Object object;
    u32 flags;
    Fill32(0, pool, sizeof(Pool));
    pool->count = count;
    if (pool->entries == 0) {
        int size = pool->count * sizeof(Entry);
        pool->entries = Task_PostLocked(size, 4, 0);
        Fill32(0, pool->entries, size);
    }
    func_02010f68(0, 0);
    func_02010f68(1, 1);
    *(volatile u32 *)0x04001000 = (*(volatile u32 *)0x04001000 & 0xffcfffef) | 0x200010;
    func_020851e4();
    func_0207ddc8(&object, data_02104e3c.context, 4);
    func_0207e03c(2, 1);
    func_0207e288(0x8000, 1);
    func_0208e830();
    func_0208e6c4();
    *(volatile u32 *)0x04000540 = 2;
    func_0208c7e4(1, 0, 1);
    func_0208c7c8(0);
    flags = (*(volatile u32 *)0x04000000 & 0x1f00) >> 8;
    *(volatile u32 *)0x04000000 = (*(volatile u32 *)0x04000000 & ~0x1f00) | ((flags | 1) << 8);
    func_0208c79c((u16 *)0x0400006c, 0);
    *(volatile u16 *)0x04000008 = (*(volatile u16 *)0x04000008 & ~3) | 2;
    *(volatile u16 *)0x04000060 &= 0xffffcffd;
    *(volatile u16 *)0x04000060 &= 0xcffb;
    *(volatile u16 *)0x04000060 = (*(volatile u16 *)0x04000060 & ~0x3000) | 8;
    *(volatile u16 *)0x04000060 = (*(volatile u16 *)0x04000060 & ~0x3000) | 0x10;
    *(volatile u16 *)0x04000060 &= 0xcfdf;
    func_0208e5c4(0, 0, 0, 0);
    func_0208e504(0, 0x1f, 0x7fff, 0x3f, 0);
    func_0208e3e8(0);
    *(volatile u32 *)0x04000580 = 0xbfff0000;
    return 1;
}

int func_02023424(void)
{
    Pool *pool = &data_0219a7fc;
    u32 mode;
    if (pool->entries != 0) {
        Task_InvokeLocked(pool->entries);
        pool->entries = 0;
    }
    mode = (*(volatile u32 *)0x04000000 & 0x1f00) >> 8;
    *(volatile u32 *)0x04000000 = (*(volatile u32 *)0x04000000 & ~0x1f00) | ((mode & ~1) << 8);
    func_0208e504(0, 0x1f, 0x7fff, 0x3f, 0);
    return 1;
}

Entry *func_020234a4(int value)
{
    Pool *pool = &data_0219a7fc;
    Entry *slot;
    int i;
    for (i = 0; i < pool->count; i++) {
        if (pool->entries[i].active == 0) break;
    }
    if (i >= pool->count) return 0;
    slot = &pool->entries[i];
    Fill32(0, slot, sizeof(Entry));
    slot->active = value;
    func_02023d34(slot);
    return slot;
}
