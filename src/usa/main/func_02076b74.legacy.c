extern unsigned short data_02101de4[2];
extern int func_02076bd8(unsigned char *p, int count, int stride, int target);
unsigned short func_02076b74(void *a, int b, int c)
{
    unsigned int i;
    for (i = 0; i < 2; i++) {
        if (func_02076bd8(a, b, c, data_02101de4[i])) return data_02101de4[i];
    }
    return 0;
}
