/* func_0200a454 — 4-word copy from one global table to another.
   dst addr = &data_02104f4c + 0x1aa8 + i*4 (mwcc splits 0x1aa8 -> +0x1000 then str #0xaa8). */

extern unsigned int data_02104f4c[];   /* dest base */
extern unsigned int data_020b476c[];   /* src  base */

void func_0200a454(void)
{
    unsigned int *dst = data_02104f4c;
    int i;
    for (i = 0; i < 4; i++)
        dst[0x6aa + i] = data_020b476c[i];
}
