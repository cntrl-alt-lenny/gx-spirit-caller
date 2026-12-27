#include <nitro/os_sync.h>

typedef struct Obj {
    char pad[8];
    int f8;
    int fc;
} Obj;

typedef void (*Callback)(void);
typedef struct {
    Callback fn;
    Callback fn4;
    int count;
    int flag;
} State;

extern char gOsThreadInfo[];
extern int data_021a9f60;
extern int data_021a9f84;
extern Obj data_021a9fa8;
extern int data_021a9e50[];
extern Callback data_021a9e60[];
extern int func_020a7008(void *p);
extern void func_020b4220(void *p);

void __exit(int unused0) {
    if (OS_TryLockMutex(&data_021a9fa8) == 0) {
        data_021a9f60 = *(int *)(*(char **)(gOsThreadInfo + 4) + 0x6c);
        data_021a9f84 = 1;
    } else if (data_021a9f60 == *(int *)(*(char **)(gOsThreadInfo + 4) + 0x6c)) {
        data_021a9f84++;
    } else {
        OS_LockMutex((char *)&data_021a9fa8);
        data_021a9f60 = *(int *)(*(char **)(gOsThreadInfo + 4) + 0x6c);
        data_021a9f84 = 1;
    }
    while (data_021a9e50[2] > 0) {
        data_021a9e60[--data_021a9e50[2]]();
    }
    if (--data_021a9f84 == 0) {
        OS_UnlockMutex(&data_021a9fa8);
    }
    if ((*(Callback *)data_021a9e50) != 0) {
        (*(Callback *)data_021a9e50)();
        (*(Callback *)data_021a9e50) = 0;
    }
    func_020b4220((void *)func_020a7008(0));
}
