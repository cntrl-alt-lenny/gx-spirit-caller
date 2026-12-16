struct Ov000State { char pad0[0xf74]; unsigned : 21; unsigned mode : 2; unsigned : 9; };

extern struct Ov000State data_ov000_021c8c8c;
extern int func_ov000_021b32f4(int index);
extern void func_ov000_021adc50(int arg);

int func_ov000_021b215c(int *args) {
    func_ov000_021adc50(func_ov000_021b32f4(args[0]));
    data_ov000_021c8c8c.mode = args[1];
    return 1;
}
