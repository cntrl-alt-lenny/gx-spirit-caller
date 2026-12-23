/* func_0206ee2c: byte-swap halfword + tail-call. */

extern void func_0206c93c(int p, unsigned int swapped);

void func_0206ee2c(int p, void *src) {
    int h = *(unsigned short *)((char *)src + 2);
    func_0206c93c(p,
        (unsigned int)(unsigned short)(((h >> 8) & 0xff) | ((h << 8) & 0xff00)));
}
