struct State {
    char pad[0x1f84];
    unsigned mode : 4;
};
extern struct State data_ov000_021c7c8c;
/* The forwarder leaves the page in r0, as used by overlay012. */
extern int func_020139b4(void);
extern char *func_02018b94(void);
extern unsigned int func_0201b7e0(void *obj);
extern void func_ov000_021af4d8(int a, int b, int c);
extern void func_ov000_021b256c(int a, int b, int c);
extern int func_ov011_021cacec(int arg);
extern void Ov012_ShowObjectPicture(int show);

int func_ov000_021b2624(int *p) {
    struct State *state = &data_ov000_021c7c8c;
    int page = p[2];
    int a = p[0];

    if (page == -1)
        page = func_020139b4();
    if (p[0] == -1)
        a = 1;
    if (func_0201b7e0(func_02018b94()) == 3) {
        func_ov000_021b256c(a, p[1], page);
    } else if (p[1] == -1) {
        switch (state->mode) {
        case 1:
            Ov012_ShowObjectPicture(1);
            break;
        case 0:
            func_ov011_021cacec(1);
            break;
        }
    } else {
        func_ov000_021af4d8(a, p[1], page);
    }
    return 1;
}
