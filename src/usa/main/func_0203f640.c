/* func_0203f640: thunk — `func_0203f32c(p + 0xc)`. */

extern void func_0203f32c(void *in, void *out);

void func_0203f640(void *p, void *arg1) {
    func_0203f32c((char *)p + 0xc, arg1);
}
