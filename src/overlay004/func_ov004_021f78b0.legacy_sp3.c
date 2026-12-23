typedef struct {
    char pad0[0x1e];
    unsigned char f1e;
} Work;

extern Work *data_ov004_02293c28;

void func_ov004_021f78b0(void) {
    data_ov004_02293c28->f1e = 1;
}
