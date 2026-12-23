#include <nitro/fs.h>
#include <runtime/string.h>

typedef unsigned int u32;
typedef unsigned short u16;
typedef struct { int a, b; } Pair;
typedef struct { int field_0,field_4,field_8,field_c,field_10; char pad14[4]; int field_18,field_1c; char tail[0x28]; } Obj_t;
typedef struct {
    u16 f0, f2, f4, f6, f8, fa, fc; short fe, f10; u16 f12, f14, f16;
    char *f18, *f1c; int f20, f24; u32 f28; int f2c; void *f30; char *f34; void *f38; char *f3c;
    u32 f40, f44; int f48; char *f4c; void *f50; int f54; char *f58;
} State;
typedef struct { u32 magic, size; u16 a, b; u32 off, len; } Header;
typedef struct { char stack1[0x600]; char stack2[0x600]; Header header; } Work;
typedef struct {
    char pad0[0x30]; int state;
    char io[0x48]; Pair pair;
    int field84, field88, field8c;
} Manager;
extern Manager data_0219b400;
extern State data_0219b2e0;
extern int data_020fe480[];
extern char data_020beb8c[], data_020bebbc[], data_020bebec[], data_020fe488[], data_020fe49c[], data_020fe4b0[];
extern char *data_0219d06c;
extern void func_02034c34(void);
extern int *func_02037968(int a, int b, int c);
extern void func_02038594(int flag);
extern int func_020397e0(void *arg, int mode);
extern void func_0203abe0(int priority);
extern int func_0207d37c(char *self, int newval);
extern void *NNS_FndCreateExpHeapEx(unsigned int start, unsigned int len, int arg);
extern int func_0207da48(char *self);
extern void NNS_SndSetMonoFlag(int n);
extern void NNS_SndInit(void);
extern void func_02088dd8(int prio);
extern void NNS_SndArcInit(Manager *self, const char *name, int a, int b);
extern void *NNS_SndHeapCreate(char *ptr, int size);
extern void func_0208c840(void);
extern int func_02097e18(void *self, int a1);
extern int FS_OpenFileFast(Obj_t *self, Pair p);
extern int FS_ConvertPathToFileID(Pair *out, const char *name);
extern void *func_02098468(void);
extern int func_020aaddc(const char *s);

int func_02034d58(char *name, char *base, int size, int priority, int arg) {
    Obj_t file;
    Pair pair;
    u32 reserve;
    char *original;
    u32 start;
    char *end;
    u32 available;
    u32 count;
    void *pool;
    Header *header;
    char *stack;

    if (!name) {
        data_0219b2e0.f12 = 0;
        return 1;
    }
    reserve = 0x3000;
    if (size < 0) {
        size = -size;
        reserve = 0;
    }
    data_0219b2e0.f44 = size;
    data_0219b2e0.fe = -1;
    data_0219b2e0.f10 = -1;
    data_0219b2e0.f2 = 0;
    original = base;
    if (data_0219b2e0.f12 & 0x8000) return 1;
    func_0208c840();
    NNS_SndInit();
    NNS_SndSetMonoFlag(0);
    data_0219b2e0.f38 = func_02098468();
    data_020fe480[1] = priority;
    strcpy(data_020beb8c, name);
    strcpy(data_020bebec, name);
    strcpy(data_020bebbc, name);
    FS_InitFile(&file);
    if (!func_02097e18(&file, (int)name)) return 0;
    if ((u32)func_020aaddc(name) >= 0x20) return 0;
    strcat(data_020bebbc, data_020fe488);
    strcat(data_020bebec, data_020fe49c);
    strcat(data_020beb8c, data_020fe4b0);
    if (!FS_ConvertPathToFileID(&pair,data_020beb8c)) return 0;
    data_0219b2e0.f18 = base;
    func_02038594(1);
    func_02037968((int)base, 0x600, arg);
    start = (u32)base;
    end = base + 0x600;
    stack = end;
    end = base + 0xc00;
    size = data_0219b2e0.f44 - ((u32)end - (u32)base);
    data_0219d06c = stack;
    FS_InitFile(&file);
    data_0219b2e0.f1c = base + 0xc00;
    if (!FS_ConvertPathToFileID(&pair,data_020bebec)) return 0;
    if (!FS_OpenFileFast(&file, pair)) return 0;
    if (FS_ReadFile(&file, base + 0xc00, 0x14) != 0x14) return 0;
    if (*(u32 *)(base + 0xc00) != 0x130) return 0;
    header = (Header *)(base + 0xc00);
    count = *(u32 *)(base + 0xc04);
    data_0219b2e0.fa = header->a;
    data_0219b2e0.f0 = header->b;
    data_0219b2e0.f14 = data_0219b2e0.fa + data_0219b2e0.f0;
    data_0219b2e0.f3c = (char *)header + *(u32 *)(base + 0xc0c);
    data_0219b2e0.f34 = data_0219b2e0.f3c + *(u32 *)(base + 0xc10);
    if ((u32)size < count) return 0;
    if (count != FS_ReadFile(&file, header, count)) return 0;
    FS_CloseFile((int *)&file);
    base = (char *)(((u32)(base + 0xc00 + count) + 3) & ~3);
    data_0219b2e0.f4c = base;
    available = data_0219b2e0.f44 - ((u32)base - start);
    FS_InitFile(&file);
    if (!FS_ConvertPathToFileID(&pair,data_020bebbc)) {
        size = 0;
        data_0219b2e0.f28 = 0;
        data_0219b2e0.f4c = 0;
    } else {
        if (!FS_OpenFileFast(&file, pair)) return 0;
        if (FS_ReadFile(&file, base, 4) != 4) return 0;
        size = *(u32 *)data_0219b2e0.f4c;
        data_0219b2e0.f28 = size;
        if (available < (u32)size) return 0;
        if (size != FS_ReadFile(&file, data_0219b2e0.f4c, size)) return 0;
        FS_CloseFile((int *)&file);
    }
    end = (char *)(((u32)(base + size) + 0x1f) & ~0x1f);
    data_0219b2e0.f58 = 0;
    if (reserve) data_0219b2e0.f58 = end;
    base = end + reserve;
    pool = NNS_SndHeapCreate(base, data_0219b2e0.f44 - ((u32)end - start) - reserve);
    if (!pool) return 0;
    if (func_020397e0(data_020beb8c, (int)(u32)data_020bebbc) < 0) return 0;
    NNS_SndArcInit(&data_0219b400, data_020beb8c, (int)pool, 0);
    func_0203abe0(priority);
    end = base + func_0207da48(*(char **)pool);
    end = (char *)(((u32)end + 0x1f) & ~0x1f);
    data_0219b2e0.f40 = data_0219b2e0.f44 - (end - original);
    data_0219b2e0.f50 = NNS_FndCreateExpHeapEx((u32)end, data_0219b2e0.f40, 0);
    func_0207d37c(data_0219b2e0.f50, 1);
    data_0219b2e0.f30 = pool;
    if (data_0219b2e0.f58) func_02088dd8(priority - 1);
    func_02034c34();
    data_0219b2e0.f12 |= 0xc000;
    return 1;
}
