typedef struct {
    char unk_0[0x1e280];
    char unk_1e280[4];
} Ov004Work;

extern Ov004Work *data_ov004_02293b54;

char *func_ov004_021e82b8(void)
{
    return data_ov004_02293b54->unk_1e280;
}
