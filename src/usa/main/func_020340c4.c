/* func_020340c4: iterate function-pointer array calling each with
 * (p, abs(b)); return first index where the callback returns 1, else
 * return -1.
 */

typedef int (*fn_02034114_t)(int, int);
extern fn_02034114_t data_020bea64[];

int func_020340c4(int p, int b) {
    int i;
    if (b < 0) b = -b;
    for (i = 0; i < 0xd; i++) {
        if (data_020bea64[i](p, b) == 1) return i;
    }
    return ~0;
}
