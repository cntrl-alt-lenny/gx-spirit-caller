struct SystemWork {
    char pad0[0x8e8];
    unsigned lowbyte : 8;
    unsigned : 24;
};

extern char *GetSystemWork(void);

unsigned int func_ov000_021b1b70(void) {
    return ((struct SystemWork *)GetSystemWork())->lowbyte;
}
