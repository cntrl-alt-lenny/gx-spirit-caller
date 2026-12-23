/* func_02067654 — null-default + single store at +0xa4. */
typedef struct Mgr Mgr;
struct Mgr {
    char _pad_00[0xa4];
    int  field_a4;
};

extern Mgr *data_021015e0;

void func_02067654(Mgr *m, int v) {
    if (m == 0) m = data_021015e0;
    m->field_a4 = v;
}
