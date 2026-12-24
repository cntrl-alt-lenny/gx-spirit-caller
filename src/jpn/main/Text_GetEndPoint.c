/* Text_GetEndPoint: copy struct's f_8/f_c to *out1/*out2. */

void Text_GetEndPoint(void *p, int *out1, int *out2) {
    *out1 = *(int *)((char *)p + 0x8);
    *out2 = *(int *)((char *)p + 0xc);
}
