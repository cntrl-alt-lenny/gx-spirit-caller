extern void func_ov000_021b397c(void *context);
extern void func_ov000_021b4014(void *context);
extern void func_ov000_021b4328(void *context);

void func_ov000_021b3774(void *context, int mode) {
    switch (mode) {
    case 0:
        func_ov000_021b397c(context);
        break;
    case 1:
        func_ov000_021b397c(context);
        func_ov000_021b4014(context);
        func_ov000_021b4014(context);
        func_ov000_021b4014(context);
        break;
    case 2:
        func_ov000_021b397c(context);
        func_ov000_021b4014(context);
        func_ov000_021b4328(context);
        func_ov000_021b4014(context);
        func_ov000_021b4328(context);
        func_ov000_021b4014(context);
        func_ov000_021b4328(context);
        break;
    }
}
