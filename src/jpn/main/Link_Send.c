extern int Link_ReadKind(void);
extern int Wireless_Send(int channel, void *data, int size);
extern void *func_02031e58(void);
extern void *func_02031fd4(void *a, int b);
extern void func_02094688(const void *src, void *dst, unsigned int size);
extern int Dwc_GetLocalPlayerId(void);
extern void func_02034834(void);
extern int func_020320a4(void *a, unsigned short b, int c, int d, int e, void *f, void (*g)(void));

int Link_Send(int channel, void *data, int size) {
    int mode = Link_ReadKind();

    switch (mode) {
    case 1:
        return Wireless_Send(channel, data, size);
    case 2: {
        void *work = func_02031e58();
        void *buffer = func_02031fd4(work, size);
        void *c;
        int d, result;

        func_02094688(data, buffer, size);

        c = func_02031e58();
        d = Dwc_GetLocalPlayerId();
        result = func_020320a4(c, channel, d, 0, size, buffer, func_02034834);
        return result != -1;
    }
    }
    return 0;
}
