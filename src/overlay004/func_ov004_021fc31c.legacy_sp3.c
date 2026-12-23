typedef struct {
    unsigned short unk_00;
    unsigned short result;
} Ov004Reply;

extern void func_ov004_021fcc10(int code);
extern void func_ov004_021fcc30(int state);

void func_ov004_021fc31c(Ov004Reply *arg) {
    if (arg->result != 0) {
        func_ov004_021fcc30(9);
        func_ov004_021fcc10(arg->result);
        return;
    }
    func_ov004_021fcc30(1);
}
