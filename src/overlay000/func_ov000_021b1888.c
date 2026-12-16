struct OverlayState {
    unsigned char pad[0xfbc];
    unsigned int active;
};

struct OverlayWork {
    unsigned char pad[0x1f70];
    unsigned int id;
};

extern struct OverlayState data_ov000_021c8c40;
extern struct OverlayWork data_ov000_021c7c8c;
extern int func_02036590(unsigned int id, int arg);

void func_ov000_021b1888(void) {
    struct OverlayWork *work = &data_ov000_021c7c8c;
    if (!data_ov000_021c8c40.active)
        return;
    func_02036590(work->id, 0);
    work->id = 0;
}
