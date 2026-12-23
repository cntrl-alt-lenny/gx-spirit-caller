extern int func_ov000_021b2ff0(char *path, int major, int minor, int index, int type);
extern void *func_02006bf0(const char *path, int alignment, int flags);

void *func_ov000_021b3044(int major, int minor, int index, int type) {
    char path[0x24];

    path[0] = 0;
    if (!func_ov000_021b2ff0(path, major, minor, index, type)) {
        return 0;
    }
    return func_02006bf0(path, 4, 0);
}
