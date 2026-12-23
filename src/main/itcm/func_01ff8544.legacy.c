/* Load the program again from the card before a restart: its header (when it does not start at
 * the front of the card), then the ARM9 and ARM7 programs the header describes. */
typedef unsigned int u32;

extern int OS_DisableIrq(void);
extern void OS_RestoreIrq(int mask);
extern void func_0209286c(void);
extern void DC_InvalidateAll(void);
extern void IC_InvalidateAll(void);
extern void DC_WaitWriteBufferEmpty(void);
extern void func_01ff8414(u32 src, void *dest, int size);

void func_01ff8544(void) {
    u32 base = *(u32 *)0x027ffc2c;

    if (base >= 0x8000)
        func_01ff8414(base, (void *)0x027ffe00, 0x160);
    {
        u32 arm9Src = *(u32 *)0x027ffe20;
        u32 arm9Dest = *(u32 *)0x027ffe28;
        u32 arm9Size = *(u32 *)0x027ffe2c;
        u32 arm7Src = *(u32 *)0x027ffe30;
        u32 arm7Dest = *(u32 *)0x027ffe38;
        u32 arm7Size = *(u32 *)0x027ffe3c;
        int mask = OS_DisableIrq();

        func_0209286c();
        DC_InvalidateAll();
        OS_RestoreIrq(mask);
        IC_InvalidateAll();
        DC_WaitWriteBufferEmpty();
        arm9Src += base;
        arm7Src += base;
        if (arm9Src < 0x8000) {
            u32 skipped = 0x8000 - arm9Src;
            arm9Dest += skipped;
            arm9Size -= skipped;
            arm9Src = 0x8000;
        }
        func_01ff8414(arm9Src, (void *)arm9Dest, arm9Size);
        func_01ff8414(arm7Src, (void *)arm7Dest, arm7Size);
    }
}
