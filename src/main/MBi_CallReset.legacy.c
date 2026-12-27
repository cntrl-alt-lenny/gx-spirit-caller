extern unsigned char *data_021a98f8;

typedef struct Callback Callback;
extern int WM_Reset(void (*callback)(Callback *));
extern void func_020a35dc(unsigned short, int);

int MBi_CallReset(void) {
    int r = WM_Reset(*(void (**)(Callback *))(data_021a98f8 + 0x508));

    func_020a35dc(1, r);
    if (r == 2) {
        r = 0;
    }
    return r;
}
