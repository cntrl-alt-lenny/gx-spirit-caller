/* The two operand pointers must stay separate to preserve the generated stores. */
void FX_DivAsync(int numerator, int denominator) {
    *(volatile unsigned short *)0x04000280 = 1;
    {
        volatile int *p = (volatile int *)0x04000290;
        p[0] = 0;
        p[1] = numerator;
    }
    {
        volatile int *q = (volatile int *)0x04000298;
        q[0] = denominator;
        q[1] = 0;
    }
}
