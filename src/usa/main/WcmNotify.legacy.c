typedef struct {
    unsigned char pad[0x2260];
    int state;
    unsigned char pad2264[0x1c];
    unsigned short f2280;
} GxState;

extern GxState *gWcmWork;
/* Defined with unsigned short id and result; int here, or the call would narrow them. */
extern void WcmNotifyEx(int id, int result, int bssDesc, int detail, int line);

void WcmNotify(int result, int bssDesc, int detail, int line) {
    short status = gWcmWork->f2280;

    gWcmWork->f2280 = 0;
    WcmNotifyEx(status, result, bssDesc, detail, line);
}
