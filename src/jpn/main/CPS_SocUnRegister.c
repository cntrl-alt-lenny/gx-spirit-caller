/* CPS_SocUnRegister: clear `(*data->ptr_4)->f_a4`. */

typedef struct entry_a4 {
    char _pad[0xa4];
    int  field;
} entry_a4_t;

typedef struct {
    char        _pad[0x4];
    entry_a4_t *ptr_4;
} data_021a63d0_t;

extern data_021a63d0_t gOsThreadInfo;

void CPS_SocUnRegister(void) {
    gOsThreadInfo.ptr_4->field = 0;
}
