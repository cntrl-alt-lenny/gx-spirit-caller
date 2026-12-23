typedef struct {
    unsigned char unk0[0x718];
    unsigned char unk718[0x7c];
    unsigned char unk794;
    unsigned char unk795;
} Ov004Work;

extern Ov004Work *data_ov004_02293c84;

void func_ov004_021fedac(void *arg)
{
    if (arg == data_ov004_02293c84->unk718) {
        data_ov004_02293c84->unk794 = 1;
    } else {
        data_ov004_02293c84->unk795 = 1;
    }
}
