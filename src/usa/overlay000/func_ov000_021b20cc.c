struct State {
    char pad[0xf84];
    unsigned :4;
    unsigned field:2;
    unsigned :26;
};

struct TaskArgs {
    unsigned int index;
    int first;
    int second;
};

extern struct State data_ov000_021c8bac;
extern char *func_ov000_021b3208(int index);
extern char *func_ov000_021b1d54(char *text);
extern void func_ov000_021ae288(unsigned int index, int a, int b, unsigned int mode);

int func_ov000_021b20cc(struct TaskArgs *args) {
    char *a = func_ov000_021b1d54(func_ov000_021b3208(args->first));
    char *b = func_ov000_021b1d54(func_ov000_021b3208(args->second));

    func_ov000_021ae288(args->index, (int)a, (int)b, data_ov000_021c8bac.field);
    return 1;
}
