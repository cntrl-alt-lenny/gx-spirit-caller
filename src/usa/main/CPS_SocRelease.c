typedef struct {
    char _pad[0xa4];
    int *f_a4;
} child_a4_t;

typedef struct {
    char _pad[0x4];
    child_a4_t *ptr_4;
} data_021a63d0_t;

extern data_021a63d0_t gOsThreadInfo;

void CPS_SocRelease(void) {
    int *q = gOsThreadInfo.ptr_4->f_a4;

    if (q != 0) {
        *q = 0;
    }
}
