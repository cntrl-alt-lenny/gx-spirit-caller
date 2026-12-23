/* func_020b0384: minimal pass-through thunk to __ieee754_pow. */

extern void __ieee754_pow(void *p);

void func_020b0384(void *p) {
    __ieee754_pow(p);
}
