struct SystemWork {
    char pad0[0x900];
    unsigned : 12;
    unsigned flag12 : 1;
    unsigned : 19;
};

extern char *GetSystemWork(void);

int func_ov000_021b1bdc(const int *value) {
    struct SystemWork *work = (struct SystemWork *)GetSystemWork();
    work->flag12 = *value;
    return 1;
}
