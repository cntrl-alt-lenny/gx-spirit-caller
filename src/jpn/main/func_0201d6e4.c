/* func_0201d6e4: clone of func_0201d6bc with different magic constant
 * (0x4f424a44 = 'DJBO'? actually 'DJBO' reversed) and base offset 0x20.
 */

extern void *func_0201d5cc(void *self, unsigned int tag);

void *func_0201d6e4(void *self) {
    char *p = (char *)func_0201d5cc(self, 0x4f424a44u);
    unsigned int len = *(unsigned int *)(p + 0xc);
    return p + 0x20 + ((len + 3) & ~3u);
}
