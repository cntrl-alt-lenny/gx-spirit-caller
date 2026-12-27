#include <nitro/os_sync.h>
#include <nitro/os_time.h>

typedef unsigned long long u64;
extern char *data_0219d9d4;
extern void DwcAuth_SetStatus(int a);
extern int DwcAuth_ProcessReply(void);
extern int func_0204014c(int arg);
extern void DwcHttp_CleanupRequest(void *self);
extern void OS_Sleep(unsigned int delay);
extern u64 _ll_udiv(u64 a, u64 b);

void DwcAuth_RunWorker(void) {
    int retries = 0;
    int mode;
    int status;
    u64 start;
    for (;;) {
        if (*(int *)(*(char **)(data_0219d9d4 + 0x1314) + 0x1ba0) != 0)
            OS_JoinThread(*(char **)(data_0219d9d4 + 0x1314) + 0x1b34);
        status = *(int *)(*(char **)(data_0219d9d4 + 0x1314) + 0x1020);
        if (status != 8) {
            *(int *)(data_0219d9d4 + 0x1008) = 0x4e84;
            status = *(int *)(*(char **)(data_0219d9d4 + 0x1314) + 0x1020);
            if (status == 7) { DwcAuth_SetStatus(20); return; }
            if (retries > 2) {
                if (status == 2) { DwcAuth_SetStatus(9); return; }
                if (status == 3) { DwcAuth_SetStatus(11); return; }
                DwcAuth_SetStatus(13); return;
            }
            ++retries;
            mode = 1;
        } else {
            status = DwcAuth_ProcessReply();
            switch (status) {
            case 21: DwcAuth_SetStatus(21); return;
            case 16:
                if (retries > 2) { DwcAuth_SetStatus(16); return; }
                ++retries;
                mode = 0;
                break;
            case 17: DwcAuth_SetStatus(status); return;
            default:
                if (retries >= 2) { DwcAuth_SetStatus(status); return; }
                ++retries;
                mode = 1;
                break;
            }
        }
        start = OS_GetTick();
        while (_ll_udiv((OS_GetTick() - start) << 6, 0x82ea) < 5000) {
            OS_LockMutex(data_0219d9d4 + 0x13d8);
            if (*(int *)(data_0219d9d4 + 0x13f0) == 1) {
                *(int *)(data_0219d9d4 + 0x1008) = 0x4e84;
                OS_UnlockMutex(data_0219d9d4 + 0x13d8);
                DwcAuth_SetStatus(20); return;
            }
            OS_UnlockMutex(data_0219d9d4 + 0x13d8);
            OS_Sleep(5000);
        }
        DwcHttp_CleanupRequest(*(void **)(data_0219d9d4 + 0x1314));
        OS_LockMutex(data_0219d9d4 + 0x13d8);
        *(int *)(data_0219d9d4 + 0x1004) = func_0204014c(mode);
        if (*(int *)(data_0219d9d4 + 0x1004) != 0) {
            *(int *)(data_0219d9d4 + 0x1008) = 0x4e84;
            OS_UnlockMutex(data_0219d9d4 + 0x13d8);
            return;
        }
        OS_UnlockMutex(data_0219d9d4 + 0x13d8);
    }
}
