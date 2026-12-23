/* func_02006934 — C-34 re-audit candidate. Typed struct-member access
 * (data_02104e3c_alias.negc / .neg8 / .p1c) instead of raw cast-offset writes.
 * Store order is source order: +0xc (negc) then +0x8 (neg8), matching the
 * orig's instruction order. TWO calls pass the PRECEDING call's own return
 * value straight through as their first argument (orig leaves r0 untouched
 * between each pair -- no extra `mov r0, #0`): OS_AllocFromArenaLo's result
 * feeds NNS_FndCreateExpHeapEx's first arg, and Task_PostLocked's result feeds the
 * second FS_TryLoadTable call's first arg.
 *
 * C-34 dual-pool fix: orig has 2 distinct pool slots for data_02104e3c_alias
 * (one symbolic, one a literal-hex trim-dodge) -- Fill32's dst argument
 * uses a raw literal-address-cast (proven recipe, see
 * src/main/func_0202a178.c) while the negc/neg8/p1c writes use the typed
 * struct symbol, so they're two distinct identifiers at the mwcc IR
 * level and don't get address-CSE'd into a single pool word.
 */

typedef struct {
    char _pad_00[0x8];
    int  neg8; /* +0x8 */
    int  negc; /* +0xc */
    char _pad_10[0xc];
    int  p1c;  /* +0x1c */
} Glob02104e3c;

extern Glob02104e3c data_02104e3c_alias;
extern void Fill32(unsigned int value, void *dst, unsigned int size);
extern int  Task_PostLocked(int a0, int a1, int a2);
extern int  NNS_FndCreateExpHeapEx(int a0, int a1, int a2);
extern void OS_EnableIrqMask(int a0);
extern int  OS_AllocFromArenaLo(int a0, int a1, int a2);
extern int  OS_GetArenaLo(int a0);
extern int  OS_GetArenaHi(int a0);
extern int  FS_TryLoadTable(int a0, int a1);

void func_02006934(void)
{
    int top, cur, size, handle;

    Fill32(0, (void *)0x02104e3c, 0x20);
    data_02104e3c_alias.negc = -1;
    data_02104e3c_alias.neg8 = -1;
    top = OS_GetArenaLo(0);
    cur = OS_GetArenaHi(0);
    size = (cur & ~3) - ((top + 3) & ~3);
    data_02104e3c_alias.p1c = NNS_FndCreateExpHeapEx(OS_AllocFromArenaLo(0, size, 4), size, 0);
    OS_EnableIrqMask(0x40000);
    handle = FS_TryLoadTable(0, 0);
    FS_TryLoadTable(Task_PostLocked(handle, 4, 4), handle);
}
