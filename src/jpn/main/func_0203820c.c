/* func_0203820c: thunk — `func_0203816c(a, -1, b, d)` (drop arg 2). */

extern int func_0203816c(int id, int b, int c);

int func_0203820c(int a, int b) {
    return func_0203816c(a, -1, b);
}
