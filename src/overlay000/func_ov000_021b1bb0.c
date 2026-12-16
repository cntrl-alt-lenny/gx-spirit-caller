extern char *GetSystemWork(void);

struct SystemFlags {
    unsigned :11;
    unsigned flag:1;
    unsigned :20;
};

int func_ov000_021b1bb0(int *value) {
    struct SystemFlags *flags = (struct SystemFlags *)(GetSystemWork() + 0x900);
    flags->flag = *value;
    return 1;
}
