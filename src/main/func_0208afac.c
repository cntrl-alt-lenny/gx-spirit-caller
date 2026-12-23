extern char data_021023c0[];

extern void func_0208aec8(int a);
extern void func_0208ae34(void);
extern void NNS_SndCaptureStartEffect(int a, int b, int c, int d, int e, void (*f)(void), char *g);

void func_0208afac(int a, int b, int c)
{
    func_0208aec8(c);
    NNS_SndCaptureStartEffect(a, b, 0, 0x7d00, 2, func_0208ae34, data_021023c0);
}
