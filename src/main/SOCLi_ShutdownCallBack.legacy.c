typedef struct {
    unsigned char pad[0x73];
    signed char field_73;
} Inner_0206da98;

typedef struct {
    char pad[4];
    Inner_0206da98 *inner;
} Outer_0206da98;

extern void CPS_TcpShutdown(void);

int SOCLi_ShutdownCallBack(Outer_0206da98 *p) {
    Inner_0206da98 *inner = p->inner;
    signed char val = inner->field_73;
    int shouldCall = 1;

    if (val != 0) {
        shouldCall = (val == 4);
    }
    if (shouldCall) {
        CPS_TcpShutdown();
    }
    return 0;
}
