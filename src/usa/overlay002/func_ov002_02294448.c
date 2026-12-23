typedef struct {
    unsigned short f0;
    unsigned short b0 : 1;
    unsigned short rest : 15;
} S;

extern int func_ov002_02280ce4(S *p, int a, int b, int c);
extern int func_ov002_021c8390(int a, int b);
extern int func_ov002_02291050(S *p, int b);

int func_ov002_02294448(S *p, int b) {
    int idx = func_ov002_02280ce4(p, p->b0, -1, 0);
    if (idx >= 0) {
        if (func_ov002_021c8390(p->b0, idx) < 0x514) {
            if (func_ov002_02291050(p, b) != 0) {
                return 1;
            }
        }
    }
    return 0;
}
