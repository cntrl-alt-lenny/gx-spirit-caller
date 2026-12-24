/* Script_IsOpen: return p->f_4 != 0 (boolean). */

int Script_IsOpen(void *p) {
    return *(int *)((char *)p + 0x4) != 0;
}
