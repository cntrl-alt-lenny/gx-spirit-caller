extern volatile int data_020c3ae0[];

typedef struct {
    int f_0;
    int f_4;
    int f_8;
    int f_c;
} ent_020c4204_t;
extern ent_020c4204_t data_020c4124[];

extern void func_02007188(int a, int b, int c);

int func_02000c4c(int idx) {
    int v = data_020c3ae0[idx];
    if (v == -1)
        return 0;
    if (v & 0xff000000) {
        int v2 = data_020c3ae0[idx];
        return v2;
    }
    {
        ent_020c4204_t *e = &data_020c4124[v];
        if (e->f_4 >= 0)
            func_02007188(e->f_4, e->f_8, 0);
    }
    {
        int v3 = data_020c3ae0[idx];
        return data_020c4124[v3].f_0;
    }
}
