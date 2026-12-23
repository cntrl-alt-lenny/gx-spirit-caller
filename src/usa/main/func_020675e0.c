/* func_020675e0 — null-default + single store at +0xa4. */
typedef struct Mgr Mgr;
struct Mgr {
    char _pad_00[0xa4];
    int  field_a4;
};

extern Mgr *data_02101500;

void func_020675e0(Mgr *m, int v) {
    if (m == 0) m = data_02101500;
    m->field_a4 = v;
}
