struct Unk02293b1c {
    unsigned char unk_000[0x124];
    unsigned char unk_124;
};

extern struct Unk02293b1c *data_ov004_02293b1c;

void func_ov004_021e5b80(unsigned char value) {
    data_ov004_02293b1c->unk_124 = value;
}
