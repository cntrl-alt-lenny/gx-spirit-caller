/* Overlay loader state. data_02104f1c is defined here, with an initialiser, so
 * mwcc 2.0 reads its fields through .bss+0 and forms its address through the
 * symbol: two pool words for one address. */
#include <nitro/mi.h>
#include <nitro/os_irq.h>

typedef struct { int cur0, cur1, ovl0, ovl1; unsigned loaded : 1; unsigned pending : 1; unsigned rest : 30; int f14; int f18; int heap; } Work;
Work data_02104f1c = {0};
typedef struct { int id; int w; } Pair;
typedef struct { int w, pad; } Kind;
extern Pair data_020c3e84[];
extern Kind data_020c3e88[];
extern int  Task_PostLocked(int a0, int a1, int a2);
extern int  NNS_FndCreateExpHeapEx(int a0, int a1, int a2);
extern int  OS_AllocFromArenaLo(int a0, int a1, int a2);
extern int  OS_GetArenaLo(int a0);
extern int  OS_GetArenaHi(int a0);
extern int  FS_TryLoadTable(int a0, int a1);
extern int FS_UnloadOverlay(int target, int id);
extern void FS_SetDefaultDMA(int x);
extern int func_02038b94(int id);
extern void DC_StoreAll(void);
extern void func_020067f8(void);
void func_02006950(void)
{
    Work *w = &data_02104f1c;
    int top, cur, size, handle;
    Fill32(0, w, sizeof(Work));
    data_02104f1c.ovl1 = -1;
    data_02104f1c.ovl0 = -1;
    top = OS_GetArenaLo(0);
    cur = OS_GetArenaHi(0);
    size = (cur & ~3) - ((top + 3) & ~3);
    data_02104f1c.heap = NNS_FndCreateExpHeapEx(OS_AllocFromArenaLo(0, size, 4), size, 0);
    OS_EnableIrqMask(0x40000);
    handle = FS_TryLoadTable(0, 0);
    FS_TryLoadTable(Task_PostLocked(handle, 4, 4), handle);
}
int func_020069f4(int i)
{
    if (data_020c3e88[i].w == 1) {
        FS_SetDefaultDMA(-1);
    } else {
        FS_SetDefaultDMA(2);
    }
    return func_02038b94(data_020c3e84[i].id);
}
void func_02006a38(void)
{
    Work *w = &data_02104f1c;
    int c = w->ovl0;
    int d = w->ovl1;
    int a = w->cur0;
    int b = w->cur1;
    int loaded = w->loaded;
    int bad;
    if (loaded) {
        FS_UnloadOverlay(0, c);
        if (d != -1) FS_UnloadOverlay(0, d);
        w->loaded = 0;
    }
    bad = func_020069f4(a) == 0;
    if (b != -1) bad |= func_020069f4(b) == 0;
    DC_StoreAll();
    if (bad) return;
    w->loaded = 1;
    w->ovl0 = data_020c3e84[a].id;
    if (b != -1) w->ovl1 = data_020c3e84[b].id;
    else w->ovl1 = -1;
    func_020067f8();
}
