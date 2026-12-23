/* func_ov002_021afab0: compute address &data_ov002_022cdba8[i] with stride 4. */

extern char data_ov002_022cdba8[];

void *func_ov002_021afab0(int i) {
    return &((int *)data_ov002_022cdba8)[i];
}
