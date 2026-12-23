struct Ov000State { char pad0[0xf74]; unsigned : 21; unsigned mode : 2; unsigned : 9; };

extern struct Ov000State data_ov000_021c8bac;
extern int func_ov000_021b3208(int index);
extern void func_ov000_021adb70(int arg);

int func_ov000_021b2070(int *args) {
    func_ov000_021adb70(func_ov000_021b3208(args[0]));
    data_ov000_021c8bac.mode = args[1];
    return 1;
}
