extern char *data_0219d910;
extern void func_02042188(void *arg);
extern int func_020919f8(void *thread);
extern void func_02091c3c(void *thread, void (*fn)(void *), void *arg, void *stack, int stack_size, int prio);
extern void func_020918f0(void *thread);

void func_02043118(void) {
    if (*(int *)(data_0219d910 + 0x1188) != 0) {
        if (func_020919f8(data_0219d910 + 0x111c) == 0) {
            return;
        }
    }
    func_02091c3c(data_0219d910 + 0x111c, func_02042188, data_0219d910, data_0219d910 + 0x1000, 0x1000, 0x10);
    func_020918f0(data_0219d910 + 0x111c);
}
