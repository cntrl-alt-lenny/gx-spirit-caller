/* func_0206763c — null-default + single store at +0xa8.
 * cmp r0,#0; ldreq r0,[&data_021015e0]; str r1,[r0,#0xa8]; bx lr.
 * data_021015e0 holds the manager pointer.
 */
typedef struct Mgr Mgr;
struct Mgr {
    char _pad_00[0xa8];
    int  field_a8;
};

extern Mgr *data_021015e0;

void func_0206763c(Mgr *m, int v) {
    if (m == 0) m = data_021015e0;
    m->field_a8 = v;
}
