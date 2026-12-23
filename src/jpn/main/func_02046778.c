/* func_02046778: compute address &data_0219da14[i] with stride 4. */

extern char data_0219da14[];

void *func_02046778(int i) {
    return &((int *)data_0219da14)[i];
}
