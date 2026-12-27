typedef struct {
    char pad[0xc];
    int **field_c;
} T_02065974;

extern int func_02054b98(int a0);
extern T_02065974 *SOC_GetHostByName(int name);

int func_02065900(int a0) {
    int result;
    T_02065974 *p;
    result = func_02054b98(a0);
    if (result != -1) {
        return result;
    }
    p = SOC_GetHostByName(a0);
    if (p == 0) {
        return 0;
    }
    return **(p->field_c);
}
