typedef struct {
    unsigned char pad_000[0x90];
    int unk_090;
} Work34;

extern Work34 *data_ov004_02293c34;
extern int func_02087f24(int *p, int frames);

int func_ov004_021f8b84(void)
{
    return func_02087f24(&data_ov004_02293c34->unk_090, 0);
}
