extern char data_021023c0[];

extern void func_0208aec8(int a);
extern void func_0208ae34(int param0, int param1, int param2, int param3, void *vt);
extern int NNS_SndCaptureStartEffect(int buffer, int size, int c, int d, int e,
        void (*callback)(int param0, int param1, int param2, int param3, void *vt), char *g);

int func_0208afac(int a, int b, int c)
{
    func_0208aec8(c);
    return NNS_SndCaptureStartEffect(a, b, 0, 0x7d00, 2, func_0208ae34, data_021023c0);
}
