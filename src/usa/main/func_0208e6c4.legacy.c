typedef unsigned int u32;

extern int func_0208e404(int *p);
extern int func_0208e430(int *p);

void func_0208e6c4(void)
{
    int a;
    int b;
    *(u32 *)0x04000600 |= 0x8000;
    do {
    } while (func_0208e430(&a) != 0);
    do {
    } while (func_0208e404(&b) != 0);
    *(u32 *)0x04000440 = 3;
    *(u32 *)0x04000454 = 0;
    *(u32 *)0x04000440 = 0;
    if (b != 0) {
        *(u32 *)0x04000448 = b;
    }
    *(u32 *)0x04000454 = 0;
    *(u32 *)0x04000440 = 2;
    *(u32 *)0x04000448 = a;
    *(u32 *)0x04000454 = 0;
}
