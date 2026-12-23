/* func_02087174: straight call sequence; save one retval, reuse it last. */
extern void func_0208881c(void);
extern void func_02095030(int a, int b, int c, int d);
extern int func_020955a8(void);
extern void func_02095678(int a);
extern void func_020955e8(int a);

void func_02087174(void) {
    int saved;
    func_0208881c();
    func_02095030(0, 0, 0, 0);
    saved = func_020955a8();
    func_02095678(1);
    func_020955e8(saved);
}
