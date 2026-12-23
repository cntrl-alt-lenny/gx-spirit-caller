/* CARD_Enable: write u32 at data_021a837c+0x0. */

extern char data_021a837c[];

void CARD_Enable(void *p) {
    *(void **)data_021a837c = p;
}
