/* func_02037a74: combine 2 halfword globals + a call result into
 * a 2-bit flag word.
 */

extern unsigned short data_0219c3a0;
extern unsigned short data_0219c3a2;
extern int            func_0203c38c(void);

int func_02037a74(void) {
    int flags = 0;
    if ((int)(data_0219c3a0 | data_0219c3a2) > 0) flags = 1;
    if (func_0203c38c() != 0) flags |= 2;
    return flags;
}
