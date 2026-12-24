/* func_0201aa60: dispatch — `x >= 10 ? func_0201a990(x) : func_0201a738(x)`. */

extern int func_0201a990(int x, void *);
extern int func_0201a738(int x, void *);

int func_0201aa60(int x, void *arg1) {
    if (x >= 10) return func_0201a990(x, arg1);
    return func_0201a738(x, arg1);
}
