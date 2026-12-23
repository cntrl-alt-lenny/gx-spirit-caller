extern void func_02020d30(int code);

/* Reports error 4, then halts. */
void func_02020fb4(void) {
    func_02020d30(4);
    for (;;) {
    }
}
