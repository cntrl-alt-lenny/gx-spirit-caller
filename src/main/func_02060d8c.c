/* func_02060d8c: in-place XOR-decrypt of buf[0..len) against a NUL-
 * terminated key string held at the global pointer data_02101358.
 * The key pointer wraps back to the start whenever the next key byte
 * is NUL (asm reloads [&data_02101358] on the zero test).
 */

extern signed char *data_02101358;

void func_02060d8c(signed char *buf, int len) {
    signed char *key = data_02101358;
    int i;
    for (i = 0; i < len; i++) {
        buf[i] ^= *key;
        key++;
        if (*key == 0) key = data_02101358;
    }
}
