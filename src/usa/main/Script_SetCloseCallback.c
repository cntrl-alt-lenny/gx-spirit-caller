/* Script_SetCloseCallback: `p->f_c = b; p->f_10 = c; return 1;` */
int Script_SetCloseCallback(void *p, int b, int c) {
    *(int *)((char *)p + 0xc) = b;
    *(int *)((char *)p + 0x10) = c;
    return 1;
}
