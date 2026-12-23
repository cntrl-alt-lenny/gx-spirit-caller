typedef struct {
    unsigned short unk0;
    unsigned short error;
} Ov004Result;

extern int func_ov004_021fca10(void);
extern void func_ov004_021fcc10(int value);
extern void func_ov004_021fcc30(int state);

void func_ov004_021fca84(Ov004Result *result) {
    if (result->error != 0) {
        func_ov004_021fcc10(result->error);
        func_ov004_021fcc30(9);
        return;
    }
    if (func_ov004_021fca10() == 0) {
        func_ov004_021fcc30(9);
    }
}
