typedef void (*fn_0206e940_t)(int x, int *header_ptr, int header_val);
extern fn_0206e940_t gSocFree;

void FreeFunc_SOCL(void *p) {
    int *hdr;

    if (p == 0) {
        return;
    }
    hdr = (int *)p - 1;
    gSocFree(0, hdr, *hdr);
}
