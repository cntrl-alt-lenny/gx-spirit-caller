extern int func_ov000_021b30dc(char *path, int major, int minor, int index, int type);
extern void *func_02006c0c(const char *path, int alignment, int flags);

void *func_ov000_021b3130(int major, int minor, int index, int type) {
    char path[0x24];

    path[0] = 0;
    if (!func_ov000_021b30dc(path, major, minor, index, type)) {
        return 0;
    }
    return func_02006c0c(path, 4, 0);
}
