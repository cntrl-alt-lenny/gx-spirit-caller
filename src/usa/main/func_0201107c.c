/* func_0201107c: bounds-check (0..1) + table lookup with stride 0xb8. */

extern char data_0218fc30[];

void *func_0201107c(int i) {
    if (i < 0 || i >= 2) return 0;
    return data_0218fc30 + i * 0xb8;
}
