typedef struct {
    unsigned short unk_00;
    unsigned short unk_02;
} Ov004Result;

extern void func_ov004_021fcc10(int value);
extern void func_ov004_021fb954(void);
extern int func_ov004_021fc3bc(void);
extern void func_ov004_021fcc30(int value);

void func_ov004_021fc400(Ov004Result *result)
{
    if (result->unk_02 != 0) {
        func_ov004_021fcc10(result->unk_02);
        func_ov004_021fb954();
    } else if (func_ov004_021fc3bc() == 0) {
        func_ov004_021fcc30(9);
    }
}
