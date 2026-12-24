#include <nitro/os_sync.h>

typedef struct Obj { char pad[8]; int f8; int fc; } Obj;
typedef struct Thread { char pad[0x6c]; int id; } Thread;
typedef struct { int pad; Thread *current; } ThreadState;
typedef struct { char pad[0x1c]; int value; } State;
typedef void (*Callback)(int);
extern Obj data_021aa130;
extern ThreadState gOsThreadInfo;
extern State data_021aa040;
extern State data_021aa064;
extern Callback data_021aa464[];
extern void exit(void *arg);
int func_020aacac(int n) {
    Callback callback;
    if (n < 1 || n > 7) return -1;
    if (OS_TryLockMutex(&data_021aa130) == 0) {
        data_021aa040.value = gOsThreadInfo.current->id;
        data_021aa064.value = 1;
    } else if (data_021aa040.value == gOsThreadInfo.current->id) {
        data_021aa064.value++;
    } else {
        OS_LockMutex((char *)&data_021aa130);
        data_021aa040.value = gOsThreadInfo.current->id;
        data_021aa064.value = 1;
    }
    callback = data_021aa464[n - 1];
    if (callback != (Callback)1) data_021aa464[n - 1] = 0;
    if (--data_021aa064.value == 0) OS_UnlockMutex(&data_021aa130);
    if (callback == (Callback)1 || (callback == 0 && n == 1)) return 0;
    if (callback == 0) exit(0);
    callback(n);
    return 0;
}
