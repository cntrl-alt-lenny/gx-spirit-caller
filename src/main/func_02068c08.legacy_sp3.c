/* func_02068c08: lazy-init singleton. If the global handle is null,
 * construct it via func_02054700 with 3 callback pointers; return the
 * (now-populated) global either way. */

extern void *data_0219ecc8;
extern void *func_02054700(int a, int b, int c, void *cb1, void *cb2, void *cb3);
extern void func_02068c6c(int *p);
extern int func_02068c7c(int *a, int *b);
extern int func_02068c90(int *p, unsigned int divisor);

void *func_02068c08(int unused0) {
    if (data_0219ecc8 == 0) {
        data_0219ecc8 = func_02054700(8, 0x64, 2, func_02068c90, func_02068c7c, func_02068c6c);
    }
    return data_0219ecc8;
}
