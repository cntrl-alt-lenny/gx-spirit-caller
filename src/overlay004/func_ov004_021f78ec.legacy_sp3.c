typedef struct {
    unsigned char unk_00[0x1d];
    unsigned char unk_1d;
} Ov004State_02293c28;

extern Ov004State_02293c28 *data_ov004_02293c28;

int func_ov004_021f78ec(void) {
    return data_ov004_02293c28->unk_1d;
}
