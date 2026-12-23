/* func_0209a838: StyleA dispatch -> r=helperA(.., cb, &out); if r return r;
 * tail func_0209b3b0(); return out. cb = func_0209b3a8. */
extern void func_0209b3a8(int value, int *ptr);
extern void func_0209b3b0(void);
extern int func_0209a874(int *value, void (*cb)(int result, int *out), int *out);
int func_0209a838(int *value) {
    int out;
    int r = func_0209a874(value, func_0209b3a8, &out);
    if (r != 0) return r;
    func_0209b3b0();
    return out;
}
