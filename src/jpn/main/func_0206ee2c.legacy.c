/* func_0206ee2c: byte-swap halfword + tail-call. */

extern int SOCL_Bind(int p, unsigned int swapped);

int func_0206ee2c(int p, void *src) {
    int h = *(unsigned short *)((char *)src + 2);
    return SOCL_Bind(p,
        (unsigned int)(unsigned short)(((h >> 8) & 0xff) | ((h << 8) & 0xff00)));
}
