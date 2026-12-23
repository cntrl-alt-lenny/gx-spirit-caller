typedef void (*Callback)(void *, void *, int);
extern char *data_0219d910;
extern void *data_0219d91c;
extern char data_020feaa0[], data_020fe978[], data_020fea2c[], data_020feab0[];
extern void func_0204185c(void *);
extern void func_0204032c(void);

void func_02043280(void) {
    Callback cb = *(Callback *)(data_0219d910 + 0x110c);
    if (data_0219d91c != 0) {
        func_0204185c(data_0219d91c);
        cb(data_020feaa0, data_0219d91c, 0);
        data_0219d91c = 0;
    }
    func_0204032c();
    if (data_0219d910 == 0) return;
    if (*(void **)(data_0219d910 + 0x1114) != 0) {
        cb(data_020fe978, *(void **)(data_0219d910 + 0x1114), 0);
        *(void **)(data_0219d910 + 0x1114) = 0;
    }
    if (*(void **)(data_0219d910 + 0x1118) != 0) {
        cb(data_020fea2c, *(void **)(data_0219d910 + 0x1118), 0);
        *(void **)(data_0219d910 + 0x1118) = 0;
    }
    cb(data_020feab0, data_0219d910, 0);
    data_0219d910 = 0;
}
