/* CARD_CheckEnabled: StyleA guard-then-tail -> if CARD_IsEnabled() return; else tail func_02093bfc(). */
extern int CARD_IsEnabled(void);
extern void func_02093bfc(void);
void CARD_CheckEnabled(void) {
    int r = CARD_IsEnabled();
    if (r != 0) return;
    func_02093bfc();
}
