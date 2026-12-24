typedef struct {
    char pad0[8];
    void *ptrs[24];
    char pad68[8];
    unsigned short h70[24];
    unsigned short ha0[24];
    unsigned int wd0;
} Q;

typedef struct {
    char pad0[0x79];
    unsigned char n;
    char pad7a[0x1e];
    Q q;
} Obj;

extern void CellAnimation_SetFrame(void *p, int unused1);
extern void CellAnimation_SetActive(void *p, int value);

int func_02029b6c(Obj *o, int a, int b, int idx, int c) {
    unsigned int frame = c;
    unsigned short second;
    unsigned short first;
    int value;
    void *v;
    Q *q = &o->q;
    int i;
    if (idx < 0) {
        i = 0;
        if (i < o->n) {
            value = (unsigned short)frame;
            first = (unsigned short)a;
            second = (unsigned short)b;
            do {
                v = q->ptrs[i];
                CellAnimation_SetFrame(v, value);
                CellAnimation_SetActive(v, 1);
                q->h70[i] = first;
                q->ha0[i] = second;
                i++;
            } while (i < o->n);
        }
    } else {
        v = q->ptrs[idx];
        CellAnimation_SetFrame(v, (unsigned short)frame);
        CellAnimation_SetActive(v, 1);
        q->h70[idx] = a;
        q->ha0[idx] = b;
    }
    return 1;
}
