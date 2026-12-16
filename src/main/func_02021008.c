extern void func_02020d84(int code);

/* Reports error 4, then halts. */
void func_02021008(void) {
    func_02020d84(4);
    for (;;) {
    }
}
