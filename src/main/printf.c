#include <nitro/os_sync.h>

typedef struct Obj {
    char pad[8];
    int f8;
    int fc;
} Obj;

extern int func_020ace14(void *stream, int value);
extern int __FileWrite(int a, int b, int c);
extern int __pformatter(int (*write)(int, int, int), void *context, const char *fmt, char *ap);
extern char data_02102764[];
extern char gOsThreadInfo[];
extern Obj data_021aa040;
extern Obj data_021aa064;
extern Obj data_021aa0d0;

int printf(const char *fmt, ...) {
    char *ap;
    int result;

    if (func_020ace14(data_02102764, -1) >= 0) {
        return -1;
    }
    if (OS_TryLockMutex(&data_021aa0d0) == 0) {
        data_021aa040.fc = *(int *)(*(char **)(gOsThreadInfo + 4) + 0x6c);
        data_021aa064.fc = 1;
    } else if (data_021aa040.fc == *(int *)(*(char **)(gOsThreadInfo + 4) + 0x6c)) {
        data_021aa064.fc = data_021aa064.fc + 1;
    } else {
        OS_LockMutex((char *)&data_021aa0d0);
        data_021aa040.fc = *(int *)(*(char **)(gOsThreadInfo + 4) + 0x6c);
        data_021aa064.fc = 1;
    }
    ap = (char *)(((unsigned int)&fmt & ~3u) + 4);
    result = __pformatter(__FileWrite, data_02102764, fmt, ap);
    if (--data_021aa064.fc == 0) {
        OS_UnlockMutex(&data_021aa0d0);
    }
    return result;
}
