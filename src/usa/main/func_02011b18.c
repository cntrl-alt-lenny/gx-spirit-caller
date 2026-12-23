/* func_02011b18: u16-table lookup + tail-call. */

extern unsigned short func_020119a8(unsigned short v);
extern unsigned short data_020b4938[];

unsigned short func_02011b18(int i) {
    return func_020119a8(data_020b4938[i]);
}
