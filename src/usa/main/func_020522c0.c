/* func_020522c0: indexed byte read at offset 0x1d of stride-0x30 record. */

extern char *data_0219e30c;

unsigned char func_020522c0(int idx) {
    return *(unsigned char *)(data_0219e30c + idx * 0x30 + 0x1d);
}
