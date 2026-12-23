/* func_020614bc: returns `p->f_4 - p->f_8`. */
int func_020614bc(void *p) {
    return *(int *)((char *)p + 0x4) - *(int *)((char *)p + 0x8);
}
