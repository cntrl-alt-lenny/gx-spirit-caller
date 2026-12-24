/* func_020624d8: tail-call func_020624e8 with `*p` (deref 1st arg). */
extern void func_020624e8(int a);
void func_020624d8(int *p) {
    func_020624e8(*p);
}
