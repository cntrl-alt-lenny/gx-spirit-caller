extern void func_02020d30(int code);

/* Reports error 1, then halts. */
void func_02020fa4(void) {
    func_02020d30(1);
    for (;;) {
    }
}
