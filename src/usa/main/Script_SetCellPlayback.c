typedef struct {
    char pad0[8];
    struct CellAnimation *ptrs[24];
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

struct CellAnimation;
extern void CellAnimation_SetFrame(struct CellAnimation *sprite, unsigned short frame);
extern void CellAnimation_SetActive(struct CellAnimation *sprite, int active);

int Script_SetCellPlayback(Obj *object, int a, int b, int index, int c) {
    unsigned int frame = c;
    unsigned short second;
    unsigned short first;
    unsigned short value;
    struct CellAnimation *v;
    Q *q = &object->q;
    int i;

    if (index < 0) {
        i = 0;
        if (i < object->n) {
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
            } while (i < object->n);
        }
    } else {
        v = q->ptrs[index];
        CellAnimation_SetFrame(v, (unsigned short)frame);
        CellAnimation_SetActive(v, 1);
        q->h70[index] = a;
        q->ha0[index] = b;
    }
    return 1;
}
