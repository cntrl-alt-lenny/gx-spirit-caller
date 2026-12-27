extern int CARD_IsEnabled(void);
extern void func_02093bfc(void);

void CARD_CheckEnabled(void) {
    int r = CARD_IsEnabled();

    if (r != 0) {
        return;
    }
    func_02093bfc();
}
