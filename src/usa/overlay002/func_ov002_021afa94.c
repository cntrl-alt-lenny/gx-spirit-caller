/* func_ov002_021afa94: return data_ov002_022cdba8 + 4 * data_ov002_022cdb98[2]. */

extern int data_ov002_022cdb98[];
extern int data_ov002_022cdba8[];

int *func_ov002_021afa94(void) {
    return &data_ov002_022cdba8[data_ov002_022cdb98[2]];
}
