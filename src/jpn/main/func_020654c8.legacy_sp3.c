extern void *data_0219e888;
extern int func_020540cc(void *p);
extern void *func_0205405c(char *s, int index);
extern void func_0206551c(void *p);

void func_020654c8(void) {
    int i;

    if (data_0219e888 == 0) {
        return;
    }
    for (i = func_020540cc(data_0219e888) - 1; i >= 0; i--) {
        func_0206551c(func_0205405c(data_0219e888, i));
    }
}
