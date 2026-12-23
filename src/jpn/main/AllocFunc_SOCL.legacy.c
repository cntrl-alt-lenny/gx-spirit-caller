/* AllocFunc_SOCL: alloc-via-global-fn + store-with-postincrement (sp2p3). */

typedef void **(*fn_0206e980_t)(int, void *);

extern fn_0206e980_t data_0219ec78;

void **AllocFunc_SOCL(void *p) {
    void *p4 = (char *)p + 4;
    void **r = data_0219ec78(0, p4);
    if (r != 0) *r++ = p4;
    return r;
}
