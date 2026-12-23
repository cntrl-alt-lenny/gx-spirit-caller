/* func_02070f28: clear `(*data->ptr_4)->f_a4`. */

typedef struct entry_a4 {
    char _pad[0xa4];
    int  field;
} entry_a4_t;

typedef struct {
    char        _pad[0x4];
    entry_a4_t *ptr_4;
} data_021a63d0_t;

extern data_021a63d0_t data_021a62f0;

void func_02070f28(void) {
    data_021a62f0.ptr_4->field = 0;
}
