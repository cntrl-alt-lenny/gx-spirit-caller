extern void func_02020d84(int code);

/* Reports error 1, then halts. */
void func_02020ff8(void) {
    func_02020d84(1);
    for (;;) {
    }
}
