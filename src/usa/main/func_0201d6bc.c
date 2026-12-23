/* func_0201d6bc: call helper with magic constant, then compute
 * `p + 0x1c + ((p->f_c + 3) & ~3)` (align next-block-start to 4).
 */

extern void *func_0201d5cc(void *self, unsigned int tag);

void *func_0201d6bc(void *self) {
    char *p = (char *)func_0201d5cc(self, 0x42474454u);
    unsigned int len = *(unsigned int *)(p + 0xc);
    return p + 0x1c + ((len + 3) & ~3u);
}
