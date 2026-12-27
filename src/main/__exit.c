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
extern int data_021aa040;
extern int data_021aa064;
extern Obj data_021aa088;
extern int data_021a9f30[];
extern Callback data_021a9f40[];
extern int func_020a70fc(void *p);
extern void func_020b4314(void *p);

void __exit(int unused0) {
    if (OS_TryLockMutex(&data_021aa088) == 0) {
        data_021aa040 = *(int *)(*(char **)(gOsThreadInfo + 4) + 0x6c);
        data_021aa064 = 1;
    } else if (data_021aa040 == *(int *)(*(char **)(gOsThreadInfo + 4) + 0x6c)) {
        data_021aa064++;
    } else {
        OS_LockMutex((char *)&data_021aa088);
        data_021aa040 = *(int *)(*(char **)(gOsThreadInfo + 4) + 0x6c);
        data_021aa064 = 1;
    }
    while (data_021a9f30[2] > 0) {
        data_021a9f40[--data_021a9f30[2]]();
    }
    if (--data_021aa064 == 0) {
        OS_UnlockMutex(&data_021aa088);
    }
    if ((*(Callback *)data_021a9f30) != 0) {
        (*(Callback *)data_021a9f30)();
        (*(Callback *)data_021a9f30) = 0;
    }
    func_020b4314((void *)func_020a70fc(0));
}
