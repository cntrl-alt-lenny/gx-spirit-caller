typedef struct {
    unsigned short unk_00;
    unsigned short unk_02;
} Ov004Result;

extern void func_ov004_021fcc30(int value);

void func_ov004_021fc2e8(Ov004Result *result)
{
    if (result->unk_02 != 0) {
        func_ov004_021fcc30(0xa);
    } else {
        func_ov004_021fcc30(0);
    }
}
