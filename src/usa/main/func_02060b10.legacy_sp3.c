extern void *data_0219e438;
extern int func_020540cc(void *p);
extern void *func_0205405c(char *s, int index);

int func_02060b10(int a, int b, int c) {
    int *e;
    int i;

    if (data_0219e438 == 0) {
        return -1;
    }
    for (i = 0; i < func_020540cc(data_0219e438); i++) {
        e = func_0205405c(data_0219e438, i);
        if (e[0] == a && e[1] == b && e[2] == c) {
            return i;
        }
    }
    return -1;
}
