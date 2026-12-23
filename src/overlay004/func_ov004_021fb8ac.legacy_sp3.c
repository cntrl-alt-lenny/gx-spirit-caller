typedef struct {
    char unk_0[0x1b140];
    int unk_1b140;
    int unk_1b144;
    char unk_1b148[0x18];
    char unk_1b160[4];
} Work_021fb8ac;

extern Work_021fb8ac *data_ov004_02293c48;
extern void func_ov004_021fccb8(void *p);

void func_ov004_021fb8ac(Work_021fb8ac *work)
{
    data_ov004_02293c48 = work;
    func_ov004_021fccb8(work->unk_1b160);
    data_ov004_02293c48->unk_1b140 = 0;
    data_ov004_02293c48->unk_1b144 = 0;
}
