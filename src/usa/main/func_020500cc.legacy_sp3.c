extern int func_0204e7f4(char *out, char *path, int count);
extern unsigned int strtoul(const char *str, char **endptr, int base);
extern int DwcMatch_HandleMatchCommand(int id, int a1, int a2, int a3, int *vals, int n);

void func_020500cc(int unused, int a1, char *path) {
    char buf[16];
    int vals[128];
    int i;

    for (i = 0; i < 128; i++) {
        if (func_0204e7f4(buf, path + 1, i) == -1) {
            break;
        }
        vals[i] = strtoul(buf, 0, 10);
    }
    DwcMatch_HandleMatchCommand(*(unsigned char *)path, a1, 0, 0, vals, i);
}
