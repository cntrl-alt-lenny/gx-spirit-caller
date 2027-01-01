#include "game/hw_registers.h"

/* The two operand pointers must stay separate to preserve the generated stores. */
void FX_DivAsync(int numerator, int denominator) {
    REG_DIVCNT = 1;
    {
        volatile int *p = (volatile int *)REG_ADDR_DIV_NUMER;
        p[0] = 0;
        p[1] = numerator;
    }
    {
        volatile int *q = (volatile int *)REG_ADDR_DIV_DENOM;
        q[0] = denominator;
        q[1] = 0;
    }
}
