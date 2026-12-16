extern int func_ov000_021b2f98(char *, int);
extern void *func_02006c0c(const char *, int, int);

void *func_ov000_021b3004(int value) {
    char path[32];

    func_ov000_021b2f98(path, value);
    return func_02006c0c(path, 4, 0);
}
