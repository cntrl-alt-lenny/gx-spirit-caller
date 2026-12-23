/* func_020675f8 — null-default + single store at +0xa0. */
typedef struct Mgr Mgr;
struct Mgr {
    char _pad_00[0xa0];
    int  field_a0;
};

extern Mgr *data_02101500;

void func_020675f8(Mgr *m, int v) {
    if (m == 0) m = data_02101500;
    m->field_a0 = v;
}
