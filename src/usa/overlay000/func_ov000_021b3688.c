extern void func_ov000_021b3890(void *context);
extern void func_ov000_021b3f28(void *context);
extern void func_ov000_021b423c(void *context);

void func_ov000_021b3688(void *context, int mode) {
    switch (mode) {
    case 0:
        func_ov000_021b3890(context);
        break;
    case 1:
        func_ov000_021b3890(context);
        func_ov000_021b3f28(context);
        func_ov000_021b3f28(context);
        func_ov000_021b3f28(context);
        break;
    case 2:
        func_ov000_021b3890(context);
        func_ov000_021b3f28(context);
        func_ov000_021b423c(context);
        func_ov000_021b3f28(context);
        func_ov000_021b423c(context);
        func_ov000_021b3f28(context);
        func_ov000_021b423c(context);
        break;
    }
}
