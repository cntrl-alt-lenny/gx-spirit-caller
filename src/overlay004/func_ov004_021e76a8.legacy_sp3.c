typedef struct {
    unsigned char unk_000[0x116];
    unsigned char unk_116;
} Ov004Params;

extern Ov004Params *data_ov004_02293b28;
extern unsigned char data_ov004_02293b24;
extern int func_ov004_021de134(Ov004Params *params);

int func_ov004_021e76a8(void) {
    if (func_ov004_021de134(data_ov004_02293b28) == 0) {
        data_ov004_02293b24 = 1;
        return 1;
    }
    if (data_ov004_02293b28->unk_116 == 1
        || (unsigned char)(data_ov004_02293b28->unk_116 + 0xfd) <= 2) {
        return 0;
    }
    return 2;
}
