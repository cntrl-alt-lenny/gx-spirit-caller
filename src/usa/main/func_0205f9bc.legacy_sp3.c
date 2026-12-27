typedef struct {
    char _pad0[0x210];
    int x210;
} Owner;

typedef struct {
    char _pad0[0x8];
    int x8;
    char _padc[0xc];
    int x18;
} Req;

extern int func_0205bdec(void *obj, int a1, int a2, void **out, int a4, int a5, int a6);
extern int func_0205fb14(Owner **self, Req *req);
extern int func_02056034(void *pp, int wait);

int func_0205f9bc(Owner **pp, int a1, int a2, int a3, int a4) {
    Owner *o = *pp;
    Req *req;
    int r;

    o->x210++;
    r = func_0205bdec(pp, 3, a1, (void **)&req, a2, a3, a4);
    if (r != 0) {
        return r;
    }
    r = func_0205fb14(pp, req);
    if (r != 0) {
        return r;
    }
    if (req->x8 != 0) {
        r = func_02056034(pp, req->x18);
        if (r != 0) {
            return r;
        }
    }
    return 0;
}
