/* func_ov002_021afb74: low byte of u16 array element at index `idx`. */

extern unsigned short data_ov002_022cdfa8[];

unsigned int func_ov002_021afb74(int idx) {
    return data_ov002_022cdfa8[idx] & 0xff;
}
