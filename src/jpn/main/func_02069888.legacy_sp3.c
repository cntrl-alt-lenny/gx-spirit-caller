typedef struct obj_020698fc obj_020698fc_t;

struct obj_020698fc {
    char   _0[0x488];
    void (*cb)(obj_020698fc_t *o, int ev, void *rec, int arg);
    char   _48c[0x8];
    int    arg;
};

extern void func_0206a6b0(obj_020698fc_t *ctx, unsigned char *p, int len, unsigned int *value,
                          unsigned short *kind);
extern int func_0206b688(char *a, int b, int c);
extern void *GsServer_CreateRecord(int unused, int a, unsigned short b);
extern int func_0206840c(int arg);
extern void *func_0206b5d0(obj_020698fc_t *o, int idx);
extern int func_0206a3d8(obj_020698fc_t *ctx, void *rec, unsigned char *p, int len, int indexed);
extern void func_0206b764(obj_020698fc_t *o, void *rec);

int func_02069888(obj_020698fc_t *o, unsigned char *p, int len) {
    unsigned short port;
    unsigned int addr;
    void *rec;
    int idx;

    if (len < 5) {
        return 4;
    }
    func_0206a6b0(o, p, len, &addr, &port);
    idx = func_0206b688((char *)o, addr, port);
    if (idx == -1) {
        rec = GsServer_CreateRecord((int)o, addr, port);
        if (func_0206840c((int)rec) != 0) {
            return 5;
        }
    } else {
        rec = func_0206b5d0(o, idx);
    }
    if (func_0206a3d8(o, rec, p, len, 0) < 0) {
        return 4;
    }
    if (idx == -1) {
        func_0206b764(o, rec);
    }
    o->cb(o, 1, rec, o->arg);
    return 0;
}
