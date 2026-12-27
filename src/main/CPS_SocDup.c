typedef struct entry_a4 {
    char _pad[0xa4];
    int  field;
} entry_a4_t;

typedef struct {
    char        _pad[0x4];
    entry_a4_t *ptr_4;
} data_021a63d0_t;

extern data_021a63d0_t gOsThreadInfo;

void CPS_SocDup(entry_a4_t *dst) {
    dst->field = gOsThreadInfo.ptr_4->field;
}
