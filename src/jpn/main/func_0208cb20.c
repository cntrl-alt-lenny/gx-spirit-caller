/* func_0208cb20: read u16 at data_021a6224+0xe. */

extern char data_021a6224[];

unsigned int func_0208cb20(void) {
    return *(unsigned short *)(data_021a6224 + 0xe);
}
