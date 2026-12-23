typedef struct {
    int state;
    int pad;
    int count;
} Obj;

extern void func_ov002_022a4920(Obj *p);
extern void func_ov002_022a4dc8(Obj *p);
extern void func_ov002_022a50d0(Obj *p);

void func_ov002_022a5848(Obj *p) {
    switch (p->state) {
    case 4:
        func_ov002_022a4dc8(p);
        break;
    case 3:
        func_ov002_022a4920(p);
        break;
    case 6:
    case 7:
    case 8:
    case 9:
        func_ov002_022a50d0(p);
        break;
    case 5:
    case 10:
        p->count++;
        break;
    }
}
