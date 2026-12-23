/* func_0200bf88: 2x2 decision matrix returning 0/1/2/3. */

int func_0200bf88(int a, int b) {
    if (a) {
        if (b) return 3;
        return 1;
    }
    if (b) return 2;
    return 0;
}
