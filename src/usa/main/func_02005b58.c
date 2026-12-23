typedef struct {
    char pad[0xa44];
    int kind;
    void *fn;
} Pool_02005b74;

extern Pool_02005b74 *data_02103c8c[];
extern void func_0208fd08(void);
extern void func_0208fd70(void);
extern void func_02005c84(int which);
extern void func_02094398(int a, void *p, int size);

void func_02005b58(int which) {
    Pool_02005b74 *p;

    switch (which) {
    case 1:
        p = data_02103c8c[0];
        break;
    case 2:
        p = data_02103c8c[1];
        break;
    default:
        p = 0;
        break;
    }
    func_02094398(0, p, 0xa4c);
    func_02005c84(which);
    p->kind = which;
    switch (which) {
    case 1:
        p->fn = func_0208fd70;
        break;
    case 2:
        p->fn = func_0208fd08;
        break;
    }
}
