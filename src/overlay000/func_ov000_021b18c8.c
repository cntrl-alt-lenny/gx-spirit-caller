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
extern void func_ov000_021b1888(void);
extern int func_02037208(int a0, int r1, int r2, int r3);

void func_ov000_021b18c8(unsigned int id) {
    struct OverlayWork *work = &data_ov000_021c7c8c;
    if (data_ov000_021c8c40.active == id)
        return;
    func_ov000_021b1888();
    func_02037208(id, -1, 0, 1);
    work->id = id;
}
