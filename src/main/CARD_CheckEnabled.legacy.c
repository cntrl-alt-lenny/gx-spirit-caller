/* CARD_CheckEnabled: StyleA guard-then-tail -> if c0cc() return it; else tail 93bfc(). */
extern int CARD_IsEnabled(void);
extern int func_02093bfc(void);
int CARD_CheckEnabled(void) {
    int r = CARD_IsEnabled();
    if (r != 0) return r;
    return func_02093bfc();
}
