typedef struct { unsigned char pad[0x2260]; int state; unsigned char pad2264[0x1c]; unsigned short f2280; } GxState;
extern GxState *data_021a07ac;
extern int WcmNotifyEx(int status, int a, int b, int c, int d);
int WcmNotify(int a, int b, int c, int d)
{
    short status = data_021a07ac->f2280;
    data_021a07ac->f2280 = 0;
    return WcmNotifyEx(status, a, b, c, d);
}
