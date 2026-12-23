/* FreeFunc_SOCL: free-style callback with allocation header (sp2p3 routing). */

typedef void (*fn_0206e940_t)(int x, int *header_ptr, int header_val);

extern fn_0206e940_t data_0219ec74;

void FreeFunc_SOCL(void *p) {
    int *hdr;
    if (p == 0) return;
    hdr = (int *)p - 1;
    data_0219ec74(0, hdr, *hdr);
}
