typedef struct {
    char unk_000[0x144];
    unsigned short unk_144;
} Ov004Work;

extern Ov004Work *data_ov004_02293c6c;

unsigned short func_ov004_021fccf4(void) {
    return data_ov004_02293c6c->unk_144;
}
