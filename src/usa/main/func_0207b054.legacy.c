typedef struct { unsigned char pad[0x2260]; int state; unsigned char pad2264[0x1c]; unsigned short f2280; } GxState;
extern GxState *data_021a07ac;
extern int func_0207aff8(int status, int a, int b, int c, int d);
int func_0207b054(int a, int b, int c, int d)
{
    short status = data_021a07ac->f2280;
    data_021a07ac->f2280 = 0;
    return func_0207aff8(status, a, b, c, d);
}
