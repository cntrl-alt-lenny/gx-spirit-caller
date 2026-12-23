typedef struct {
    unsigned char unk_000[0x400];
    unsigned char unk_400[1];
} Ov004Work02293c30;

extern Ov004Work02293c30 *data_ov004_02293c30;

unsigned char *func_ov004_021f8b00(void) {
    return data_ov004_02293c30->unk_400;
}
