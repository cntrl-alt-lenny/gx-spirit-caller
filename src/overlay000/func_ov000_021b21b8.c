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

extern struct State data_ov000_021c8c8c;
extern char *func_ov000_021b32f4(int index);
extern char *func_ov000_021b1e40(char *text);
extern void func_ov000_021ae394(unsigned int index, int a, int b, unsigned int mode);

int func_ov000_021b21b8(struct TaskArgs *args) {
    char *a = func_ov000_021b1e40(func_ov000_021b32f4(args->first));
    char *b = func_ov000_021b1e40(func_ov000_021b32f4(args->second));

    func_ov000_021ae394(args->index, (int)a, (int)b, data_ov000_021c8c8c.field);
    return 1;
}
