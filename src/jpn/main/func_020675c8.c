/* func_020675c8 — null-default + single store at +0xa8.
 * cmp r0,#0; ldreq r0,[&data_02101500]; str r1,[r0,#0xa8]; bx lr.
 * data_02101500 holds the manager pointer.
 */
typedef struct Mgr Mgr;
struct Mgr {
    char _pad_00[0xa8];
    int  field_a8;
};

extern Mgr *data_02101500;

void func_020675c8(Mgr *m, int v) {
    if (m == 0) m = data_02101500;
    m->field_a8 = v;
}
