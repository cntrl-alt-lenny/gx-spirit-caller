typedef struct {
    int key; /* +0x0 */
    int stride; /* +0x4 byte advance to next element */
} Elem0207e7d8;

typedef struct {
    char _pad00[0xc];
    unsigned short off; /* +0xc first-element byte offset */
    unsigned short count; /* +0xe element count */
} Cont0207e7d8;

void *NNS_G2dFindBinaryBlock(Cont0207e7d8 *p, int key) {
    char *e = (char *)p + p->off;
    unsigned short i, n;

    n = p->count;
    for (i = 0; i < n; i++) {
        if (((Elem0207e7d8 *)e)->key == key) {
            return e;
        }
        e += ((Elem0207e7d8 *)e)->stride;
    }
    return 0;
}
