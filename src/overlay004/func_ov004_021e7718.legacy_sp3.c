typedef struct {
    unsigned char pad_000[0x116];
    unsigned char unk_116;
    unsigned char unk_117[1];
} Work_021e7718;

extern Work_021e7718 *data_ov004_02293b28;
extern unsigned char data_ov004_02293b24;

extern int func_ov004_021de638(void);
extern void func_ov004_021f82a8(unsigned char *src);
extern void func_ov004_021ff92c(Work_021e7718 **work);

void func_ov004_021e7718(int save)
{
    func_ov004_021de638();
    if (save != 0 && data_ov004_02293b28->unk_116 == 0 && data_ov004_02293b24 == 1) {
        func_ov004_021f82a8(data_ov004_02293b28->unk_117);
    }
    func_ov004_021ff92c(&data_ov004_02293b28);
}
