typedef struct {
    unsigned char pad_000[0x4f0];
    unsigned char unk_4f0[4];
} WifiWork;

extern WifiWork *data_ov004_02293c30;
extern void func_ov004_021f7fa4(const unsigned char *src, unsigned char *dst);

void func_ov004_021f88bc(const unsigned char *src)
{
    func_ov004_021f7fa4(src, data_ov004_02293c30->unk_4f0);
}
