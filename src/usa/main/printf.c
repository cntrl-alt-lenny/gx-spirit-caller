#include <nitro/os_sync.h>

typedef struct Obj {
    char pad[8];
    int f8;
    int fc;
} Obj;

extern int func_020acd20(void *stream, int value);
extern int __FileWrite(int a, int b, int c);
extern int __pformatter(int (*write)(int, int, int), void *context, const char *fmt, char *ap);
extern char data_02102684[];
extern char gOsThreadInfo[];
extern Obj data_021a9f60;
extern Obj data_021a9f84;
extern Obj data_021a9ff0;

int printf(const char *fmt, ...) {
    char *ap;
    int result;

    if (func_020acd20(data_02102684, -1) >= 0) {
        return -1;
    }
    if (OS_TryLockMutex(&data_021a9ff0) == 0) {
        data_021a9f60.fc = *(int *)(*(char **)(gOsThreadInfo + 4) + 0x6c);
        data_021a9f84.fc = 1;
    } else if (data_021a9f60.fc == *(int *)(*(char **)(gOsThreadInfo + 4) + 0x6c)) {
        data_021a9f84.fc = data_021a9f84.fc + 1;
    } else {
        OS_LockMutex((char *)&data_021a9ff0);
        data_021a9f60.fc = *(int *)(*(char **)(gOsThreadInfo + 4) + 0x6c);
        data_021a9f84.fc = 1;
    }
    ap = (char *)(((unsigned int)&fmt & ~3u) + 4);
    result = __pformatter(__FileWrite, data_02102684, fmt, ap);
    if (--data_021a9f84.fc == 0) {
        OS_UnlockMutex(&data_021a9ff0);
    }
    return result;
}
