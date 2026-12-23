/* func_0200bfb0: 2x2 decision matrix on (a == 2, b == 2). */

int func_0200bfb0(int a, int b) {
    if (a == 2) {
        if (b == 2) return 3;
        return 1;
    }
    if (b == 2) return 2;
    return 0;
}
