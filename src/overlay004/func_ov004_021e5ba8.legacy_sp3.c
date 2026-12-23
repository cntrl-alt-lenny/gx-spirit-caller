typedef struct {
    char pad_000[0x11c];
    unsigned char unk_11c;
} Data_ov004_02293b1c;

extern Data_ov004_02293b1c *data_ov004_02293b1c;

int func_ov004_021e5ba8(void) {
    return data_ov004_02293b1c->unk_11c;
}
