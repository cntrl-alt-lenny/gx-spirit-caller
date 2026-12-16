typedef struct {
    unsigned char pad[0xfc0];
    unsigned low : 10;
    unsigned value : 8;
    unsigned high : 14;
} OverlayState;

extern OverlayState data_ov000_021c8c40;

void func_ov000_021b1910(unsigned value) {
    data_ov000_021c8c40.value = value;
}
