#include <nitro/mi.h>

typedef void (*fn_02041470_t)(void *a, int v, int z);
typedef struct {
    char _pad[0x1014];
    fn_02041470_t fn;
} ctx_02041470_t;
typedef struct { void *label; void *value; } Entry;
extern void func_02040c70(char *self, Entry *entries, int n);
extern void DwcHttp_CleanupBuffer(ctx_02041470_t *ctx, int *p);
extern void *data_020fe898;
extern void *data_020fe8b0;
void DwcHttp_CleanupRequest(char *self) {
    fn_02041470_t fn = *(fn_02041470_t *)(self + 0x1014);
    if (self == 0) return;
    func_02040c70(self, (Entry *)(self + 0x1a34), 0x20);
    DwcHttp_CleanupBuffer((ctx_02041470_t *)self, (int *)(self + 0x1a04));
    DwcHttp_CleanupBuffer((ctx_02041470_t *)self, (int *)(self + 0x19f4));
    if (*(int *)(self + 0x19c8) != 0) {
        fn(&data_020fe898, *(int *)(self + 0x19c8), 0);
        *(int *)(self + 0x19c8) = 0;
    }
    if (*(int *)(self + 0x19cc) != 0) {
        fn(&data_020fe8b0, *(int *)(self + 0x19cc), 0);
        *(int *)(self + 0x19cc) = 0;
    }
    MI_CpuFill8(self, 0, 0x1c10);
}
