/* CPS_TcpConnect: guard on gOsThreadInfo's f_a4 object; dispatch to one of
 * two handlers based on its field_9 flag byte, tail-calling either and
 * returning its result. p==0 returns 1. */

typedef struct {
    unsigned char _pad_00[0x9];
    unsigned char field_9;
} Obj_02070d34_t;

typedef struct {
    unsigned char _pad_00[0xa4];
    Obj_02070d34_t *f_a4;
} Intermediate_02070d34_t;

typedef struct {
    unsigned char _pad_00[4];
    Intermediate_02070d34_t *ptr_4;
} Data_021a63d0_02070d34_t;

extern Data_021a63d0_02070d34_t gOsThreadInfo;
extern int CPSi_SslConnect(Obj_02070d34_t *connection);
extern int CPSi_TcpConnectRaw(Obj_02070d34_t *self);

int CPS_TcpConnect(void) {
    Obj_02070d34_t *p = gOsThreadInfo.ptr_4->f_a4;
    if (p == 0) {
        goto ret1;
    }
    if (p->field_9 == 0) {
        goto call2;
    }
    return CPSi_SslConnect(p);
call2:
    return CPSi_TcpConnectRaw(p);
ret1:
    return 1;
}
