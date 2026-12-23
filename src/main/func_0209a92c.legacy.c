/* func_0209a92c: StyleA dispatch -> r=helperA(.., cb, &out); if r return r;
 * tail func_0209b4a4(); return out. cb = func_0209b49c. */
extern void func_0209b49c(int value, int *ptr);
extern void func_0209b4a4(void);
extern int func_0209a968(int *value, void (*cb)(int result, int *out), int *out);
int func_0209a92c(int *value) {
    int out;
    int r = func_0209a968(value, func_0209b49c, &out);
    if (r != 0) return r;
    func_0209b4a4();
    return out;
}
