/* func_0203f690: thunk — `func_0203f37c(p + 0xc)`. */

extern void func_0203f37c(void *in, void *out);

void func_0203f690(void *p, void *arg1) {
    func_0203f37c((char *)p + 0xc, arg1);
}
