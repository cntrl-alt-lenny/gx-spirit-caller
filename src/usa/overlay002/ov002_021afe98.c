/* func_ov002_021afe98: signed-shift high byte of u16 array element. */

extern unsigned short data_ov002_022cdfa8[];

int func_ov002_021afe98(int idx) {
    return (int)data_ov002_022cdfa8[idx] >> 8;
}
