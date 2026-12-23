struct State {
    unsigned char pad[0xfc0];
    unsigned flags;
};

extern struct State data_ov000_021c8b60;
extern void *func_02006bf0(const char *path, int mode, void *buffer);
extern void func_ov000_021b11b8(void *data);

void func_ov000_021b12cc(const char *path) {
    func_ov000_021b11b8(func_02006bf0(path, 4, 0));
    data_ov000_021c8b60.flags |= 0x40000;
}
