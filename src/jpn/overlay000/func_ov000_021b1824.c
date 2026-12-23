typedef struct {
    unsigned char pad[0xfc0];
    unsigned low : 10;
    unsigned value : 8;
    unsigned high : 14;
} OverlayState;

extern OverlayState data_ov000_021c8b60;

void func_ov000_021b1824(unsigned value) {
    data_ov000_021c8b60.value = value;
}
