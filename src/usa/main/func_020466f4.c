/* func_020466f4: compute address &data_0219da94[i] with stride 8. */

extern char data_0219da94[];

void *func_020466f4(int i) {
    return &((struct { int a, b; } *)data_0219da94)[i];
}
