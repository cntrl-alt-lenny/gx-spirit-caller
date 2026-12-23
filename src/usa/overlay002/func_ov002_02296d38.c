typedef struct {
    unsigned short pad;
    unsigned short side : 1;
} Obj;

typedef struct {
    int pad0[3];
    int c;
    char pad1[0x874 - 0x10];
    int d;
} Data;

extern Data data_ov002_022cf08c;
extern int func_ov002_021bbdcc(int a);

int func_ov002_02296d38(Obj *arg0) {
    int idx;
    int sum;
    int a = func_ov002_021bbdcc(0);
    sum = func_ov002_021bbdcc(1);
    idx = (1 - arg0->side) & 1;
    sum = a + sum + data_ov002_022cf08c.c + data_ov002_022cf08c.d;
    return *(int *)((char *)&data_ov002_022cf08c + idx * 0x868) <= sum * 300;
}
