extern unsigned char *data_021a9818;

typedef struct Callback Callback;
extern int WM_Reset(void (*callback)(Callback *));
extern void func_020a34e8(unsigned short, int);

int MBi_CallReset(void) {
    int r = WM_Reset(*(void (**)(Callback *))(data_021a9818 + 0x508));

    func_020a34e8(1, r);
    if (r == 2) {
        r = 0;
    }
    return r;
}
