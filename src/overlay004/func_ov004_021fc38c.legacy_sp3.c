extern void func_ov004_021fcc10(int a);
extern void func_ov004_021fcc30(int a);

struct Arg {
    unsigned short unk0;
    unsigned short unk2;
};

void func_ov004_021fc38c(struct Arg *arg) {
    if (arg->unk2 != 0) {
        func_ov004_021fcc10(arg->unk2);
        return;
    }
    func_ov004_021fcc30(1);
}
