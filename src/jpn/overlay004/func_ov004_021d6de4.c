typedef struct {
    char padding[0xb6c];
    int index;
} CallbackState;
extern CallbackState data_02103fcc;
extern int (*data_ov004_02209e4c[])(void);

int func_ov004_021d6de4(void) {
    int (*callback)(void);
    callback = data_ov004_02209e4c[data_02103fcc.index];
    if (callback != 0) {
        if (callback() != 0) {
            data_02103fcc.index++;
        }
        return 0;
    }
    return 1;
}
