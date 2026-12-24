struct State {
    char pad[0x1f84];
    unsigned mode : 4;
};
extern struct State data_ov000_021c7bac;
/* The forwarder leaves the page in r0, as used by overlay012. */
extern int func_02013980(void);
extern char *func_02018b60(void);
extern unsigned int func_0201b7a0(void *obj);
extern void func_ov000_021af3ec(int a, int b, int c);
extern void func_ov000_021b2480(int a, int b, int c);
extern int func_ov011_021cac28(int arg);
extern void Ov012_ShowObjectPicture(int show);

int func_ov000_021b2538(int *p) {
    struct State *state = &data_ov000_021c7bac;
    int page = p[2];
    int a = p[0];

    if (page == -1)
        page = func_02013980();
    if (p[0] == -1)
        a = 1;
    if (func_0201b7a0(func_02018b60()) == 3) {
        func_ov000_021b2480(a, p[1], page);
    } else if (p[1] == -1) {
        switch (state->mode) {
        case 1:
            Ov012_ShowObjectPicture(1);
            break;
        case 0:
            func_ov011_021cac28(1);
            break;
        }
    } else {
        func_ov000_021af3ec(a, p[1], page);
    }
    return 1;
}
