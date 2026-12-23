typedef struct {
    unsigned char pad_000[0x4f5];
    unsigned char unk_4f5;
} WifiWork;

extern WifiWork *data_ov004_02293c30;

void func_ov004_021f8aec(int value)
{
    data_ov004_02293c30->unk_4f5 = value;
}
