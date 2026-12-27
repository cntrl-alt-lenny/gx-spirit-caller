#include <nitro/os_sync.h>

typedef struct Obj {
    char pad[8];
    int f8;
    int fc;
} Obj;

extern int SOCL_SocketIsInvalid(int param0);
extern int OS_GetProcMode(void);
extern int SOCLi_ReadAndConsumeBuffer(void *self, int u1, int u2, unsigned short *port,
    unsigned int *addr, int a6, int flags);

static inline int is_valid(void *self) {
    int valid = 0;

    if (self) {
        valid = ((*(short *)((char *)self + 0x70) & 1) != 0);
    }
    return valid;
}

int SOCLi_ReadFrom(void *socket, int buffer, int size, unsigned short *port, unsigned int *addr,
    int flags) {
    char *p;
    int mode;
    int ret;
    int valid;
    int special;

    if (SOCL_SocketIsInvalid((int)socket)) {
        return -28;
    }
    if ((flags & 4) || *(signed char *)((char *)socket + 0x72) == 0) {
        if (*(signed char *)((char *)socket + 0x73) == 4) {
            return -28;
        }
        mode = 0;
    } else {
        if (OS_GetProcMode() == 18) {
            return -28;
        }
        mode = 1;
    }
    valid = is_valid(socket);
    if (valid == 0) {
        return -39;
    }
    special = 1;
    if (*(signed char *)((char *)socket + 0x73) != 0 && *(signed char *)((char *)socket +
        0x73) != 4) {
        special = 0;
    }
    if (special) {
        if (!(*(volatile short *)((char *)socket + 0x70) & 4) ||
            (*(volatile short *)((char *)socket + 0x70) & 8)) {
            return -56;
        }
    }
    p = *(char **)((char *)socket + 0x64);
    if (!(mode & 1)) {
        if (!OS_TryLockMutex((Obj *)(p + 0xe0))) {
            return -6;
        }
    } else {
        OS_LockMutex(p + 0xe0);
    }
    ret = SOCLi_ReadAndConsumeBuffer(socket, buffer, size, port, addr, mode, flags);
    OS_UnlockMutex(p + 0xe0);
    return ret;
}
