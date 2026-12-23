extern char data_020c69a8[];
extern int data_020b4674;
extern int *func_02006bf0(void *a, int b, int c);
extern int func_0202b08c(int i);
extern void Task_InvokeLocked(void *p);

int func_0202b6f8(int key) {
    int r = -1;
    int *tab;
    int i;
    if (key == 0) {
        return r;
    }
    tab = func_02006bf0(data_020c69a8, 4, 0);
    for (i = 1; i < data_020b4674; i++) {
        if (key == tab[i]) {
            r = func_0202b08c(i);
            break;
        }
    }
    if (tab != 0) {
        Task_InvokeLocked(tab);
    }
    return r;
}
