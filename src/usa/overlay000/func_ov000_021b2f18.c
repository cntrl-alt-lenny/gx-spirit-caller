extern int func_ov000_021b2eac(char *, int);
extern void *func_02006bf0(const char *, int, int);

void *func_ov000_021b2f18(int value) {
    char path[36];

    func_ov000_021b2eac(path, value);
    return func_02006bf0(path, 4, 0);
}
