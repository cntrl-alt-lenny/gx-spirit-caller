#include <nitro/os_sync.h>

typedef struct {
    char pad_00[0x68];
    char *field_68;
    char pad_6c[0x04];
    short field_70;
    signed char field_72;
    signed char field_73;
} Obj_0206d96c_t;

extern int SOCL_SocketIsInvalid(Obj_0206d96c_t *);
extern int SOCLi_WriteBuffer(Obj_0206d96c_t *a, char *b, int c, unsigned short d, int e, int flag);

int SOCL_WriteTo(Obj_0206d96c_t *a, char *data, int size, unsigned short port, int address,
    int flags) {
    int ok;
    int result;
    void *p;
    int flag;
    char *base68;

    if (SOCL_SocketIsInvalid(a) != 0) {
        return -0x1c;
    }
    ok = 0;
    if (a != 0) {
        ok = (a->field_70 & 1) != 0;
    }
    if (!ok) {
        return -0x27;
    }
    ok = 1;
    if (a->field_73 == 0) {
        /* ok stays 1 */
    } else if (a->field_73 != 4) {
        ok = 0;
    }
    if (!ok) {
        goto L_250;
    }
    if (!(*(volatile short *)& a->field_70 & 4)) {
        goto L_240;
    }
    if (!(*(volatile short *)& a->field_70 & 8)) {
        goto L_250;
    }
L_240:
    return -0x38;
L_250:
    base68 = a->field_68;
    if (flags & 4) {
        goto L_26c;
    }
    if (a->field_72 != 0) {
        goto L_290;
    }
L_26c:
    p = base68 + 0xe0;
    result = OS_TryLockMutex(p);
    if (result == 0) {
        return -0x6;
    }
    flag = 0;
    goto L_29c;
L_290:
    p = base68 + 0xe0;
    OS_LockMutex(p);
    flag = 1;
L_29c:
    result = SOCLi_WriteBuffer(a, data, size, port, address, flag);
    p = base68 + 0xe0;
    OS_UnlockMutex(p);
    return result;
}
