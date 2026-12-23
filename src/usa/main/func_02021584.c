/* func_02021584: return p->f_4 != 0 (boolean). */

int func_02021584(void *p) {
    return *(int *)((char *)p + 0x4) != 0;
}
