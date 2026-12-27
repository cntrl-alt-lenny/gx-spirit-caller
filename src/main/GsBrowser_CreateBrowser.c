/* GsBrowser_CreateBrowser: gate on (p6==0 && data_0219e3f0!=1); allocate a 0x638-byte
 * object via GsMem_Alloc, fill in f_630/f_634/f_624, then call
 * func_0206b31c and GsQuery_InitQueries with several trailing stack-passed args.
 */
typedef struct {
    char pad0[0x624];
    int f_624;
    char pad1[0x630 - 0x628];
    int f_630;
    int f_634;
} Obj;

extern int data_0219e3f0;

extern Obj *GsMem_Alloc(int size);
extern void func_0206b31c(void *ctx, void *self, int p1, int p2, int p3, int force,
                           void (*callback)(void *, unsigned int, void *, void *), Obj *obj);
extern void GsQuery_InitQueries(Obj *obj, int p4, int p5, int force, void (*fn)(int, int, void *,
        void *), Obj *obj2);
extern void GsBrowser_HandleListEvent(void *ctx, unsigned int state, void *rec, void *o);
extern void func_0206904c(int unused, int mode, void *ref, void *o);

Obj *GsBrowser_CreateBrowser(void *self, int p1, int p2, int p3, int p4, int p5, int p6, int p7, int p8) {
    Obj *obj;

    if (p6 == 0) {
        if (data_0219e3f0 != 1) {
            return 0;
        }
    }
    obj = GsMem_Alloc(0x638);
    if (obj == 0) {
        return 0;
    }
    obj->f_630 = p7;
    obj->f_634 = p8;
    obj->f_624 = 0;

    func_0206b31c((char *)obj + 0x4c, self, p1, p2, p3, p6, GsBrowser_HandleListEvent, obj);
    GsQuery_InitQueries(obj, p4, p5, p6, func_0206904c, obj);

    return obj;
}
