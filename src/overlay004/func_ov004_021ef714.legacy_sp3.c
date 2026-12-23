typedef struct {
    unsigned char pad_00[0x14];
    unsigned char unk_14;
} Ov004State;

extern Ov004State *data_ov004_02293bbc;

extern int func_ov004_021fed24(int arg0);
extern void func_ov004_021e7300(void);
extern void func_ov004_021f8be8(int arg0);
extern void func_ov004_021e729c(int arg0);
extern void func_ov004_021e7274(int arg0);
extern void func_ov004_021e7288(int arg0);
extern int func_ov004_021ef2f0(int arg0);
extern void func_ov004_021e7958(void (*arg0)(void));
extern void func_ov004_021ef6e8(void);

void func_ov004_021ef714(void) {
    if (func_ov004_021fed24(1) != 0) {
        return;
    }
    if (func_ov004_021fed24(0) != 0) {
        return;
    }
    func_ov004_021e7300();
    func_ov004_021f8be8(0x14);
    if (data_ov004_02293bbc->unk_14 == 0) {
        func_ov004_021e729c(0);
        func_ov004_021e7274(0);
    } else {
        if (func_ov004_021ef2f0(0x1a) != 0) {
            func_ov004_021e7288(0);
        }
        func_ov004_021e7274(0);
    }
    func_ov004_021e7958(func_ov004_021ef6e8);
}
