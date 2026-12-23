extern char *GetSystemWork(void);

struct SystemFlags {
    unsigned :9;
    unsigned mode:2;
    unsigned :21;
};

int func_ov000_021b1b1c(void) {
    struct SystemFlags *flags = (struct SystemFlags *)(GetSystemWork() + 0x900);
    flags->mode = 3;
    return 1;
}
