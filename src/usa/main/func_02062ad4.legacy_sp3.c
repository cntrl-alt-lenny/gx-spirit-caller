extern int func_02062e78(void *a0, int mode, void *arg2, int *out);
extern int func_02062df8(void *a0);

int func_02062ad4(void *a0) {
    int local;

    if (func_02062e78(a0, 6, (void *)7, &local) == 0) {
        return 0;
    }
    if (local != 0) {
        return 1;
    }
    return func_02062df8(a0) != 0;
}
