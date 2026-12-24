extern char data_021022e0[];

extern void func_0208ade0(int a);
extern void func_0208ad4c(void);
extern int NNS_SndCaptureStartEffect(int a, int b, int c, int d, int e, void (*f)(void), char *g);

int func_0208aec4(int a, int b, int c)
{
    func_0208ade0(c);
    return NNS_SndCaptureStartEffect(a, b, 0, 0x7d00, 2, func_0208ad4c, data_021022e0);
}
