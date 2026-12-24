/* CPS_SetUdpCallback: null-checked store of arg at offset 0x38 of pointer-chain. */

typedef struct {
    char _pad[0x38];
    int  f_38;
} child_a4_inner_t;

typedef struct {
    char              _pad[0xa4];
    child_a4_inner_t *f_a4;
} child_a4_t;

typedef struct {
    char        _pad[0x4];
    child_a4_t *ptr_4;
} data_021a63d0_t;

extern data_021a63d0_t gOsThreadInfo;

void CPS_SetUdpCallback(int arg) {
    child_a4_inner_t *q = gOsThreadInfo.ptr_4->f_a4;
    if (q != 0) q->f_38 = arg;
}
