/* func_ov005_021aa3d0: Fill32 a 0x5c-byte global, return 1. */

extern void Fill32(unsigned int value, void *dest, int size_bytes);
extern char data_ov005_021b1c4c[];

int func_ov005_021aa3d0(void) {
    Fill32(0, data_ov005_021b1c4c, 0x5c);
    return 1;
}
