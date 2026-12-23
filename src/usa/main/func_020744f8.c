/* func_020744f8: tail-call func_02094500(&data_021a063c, 0, 0x170). */

extern int func_02094500(void *p, int a, int b);

extern char data_021a063c[];

int func_020744f8(void) {
    return func_02094500(data_021a063c, 0, 0x170);
}
