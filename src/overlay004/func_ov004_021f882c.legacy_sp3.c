typedef struct {
    unsigned char pad_000[0x440];
    unsigned char unk_440[0x20];
} WifiWork;

extern WifiWork *data_ov004_02293c30;
extern void func_02094688(const void *src, void *dst, int size);

void func_ov004_021f882c(void *dst)
{
    func_02094688(data_ov004_02293c30->unk_440, dst, 0x20);
}
