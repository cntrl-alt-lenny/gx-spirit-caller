struct State {
    unsigned char pad[0xfc0];
    unsigned flags;
};

extern struct State data_ov000_021c8c40;
extern void *func_02006c0c(const char *path, int mode, void *buffer);
extern void func_ov000_021b12a4(void *data);

void func_ov000_021b13b8(const char *path) {
    func_ov000_021b12a4(func_02006c0c(path, 4, 0));
    data_ov000_021c8c40.flags |= 0x40000;
}
