/* func_02070e54: obj = data_021a63d0->mgr->obj; if !obj return;
 * obj->f9 ? func_02074dcc() : func_02070ec4(). */

typedef struct Obj {
    char _pad09[0x9];
    unsigned char f9;       /* +0x9 (ldrb) */
} Obj;

typedef struct Mgr {
    char _pad_a4[0xa4];
    Obj *obj;               /* +0xa4 */
} Mgr;

typedef struct Root {
    char _pad04[0x4];
    Mgr *mgr;               /* +0x4 */
} Root;

extern Root data_021a63d0;
extern void func_02074dcc(void);
extern void func_02070ec4(void *self);

void func_02070e54(void) {
    Obj *obj = data_021a63d0.mgr->obj;
    if (obj == 0)
        return;
    if (obj->f9 != 0)
        func_02074dcc();
    else
        func_02070ec4(obj);
}
