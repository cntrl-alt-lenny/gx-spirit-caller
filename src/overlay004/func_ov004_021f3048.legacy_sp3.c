extern int func_ov004_021fa81c(void);
extern void func_ov004_021e7958(void (*callback)(void));
extern void func_ov004_021f32dc(void);

void func_ov004_021f3048(void) {
    if (func_ov004_021fa81c()) {
        return;
    }
    func_ov004_021e7958(func_ov004_021f32dc);
}
