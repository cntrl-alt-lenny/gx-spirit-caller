typedef struct {
    unsigned char pad[0x2260];
    int state;
    unsigned char pad2264[0x1c];
    unsigned short f2280;
} GxState;

extern GxState *gWcmWork;
extern void WcmNotifyEx(int status, int a, int b, int c, int d);

void WcmNotify(int a, int b, int c, int d) {
    short status = gWcmWork->f2280;

    gWcmWork->f2280 = 0;
    WcmNotifyEx(status, a, b, c, d);
}
