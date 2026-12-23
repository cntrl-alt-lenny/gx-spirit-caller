typedef struct {
    char pad_000[0x604];
    unsigned char flag_604;
} Ov004Work;

extern Ov004Work *data_ov004_02293c1c;

void func_ov004_021f726c(void) {
    data_ov004_02293c1c->flag_604 = 1;
}
