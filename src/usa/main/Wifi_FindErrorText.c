/* Wifi_FindErrorText: iterate function-pointer array calling each with
 * (p, abs(b)); return first index where the callback returns 1, else
 * return -1.
 */

typedef int (*fn_02034114_t)(int, int);
extern fn_02034114_t gWifiErrorTextMatchers[];

int Wifi_FindErrorText(int p, int b) {
    int i;
    if (b < 0) b = -b;
    for (i = 0; i < 0xd; i++) {
        if (gWifiErrorTextMatchers[i](p, b) == 1) return i;
    }
    return ~0;
}
