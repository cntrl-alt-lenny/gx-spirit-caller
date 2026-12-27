typedef struct {
    char           _0[0x50];
    char           buf[0x14];
    unsigned short seq;
    unsigned short id;
} obj_02062eec_t;

extern unsigned char data_02101450[];
extern int func_020614bc(void *p);
extern int func_02064338(void *self);
extern int func_02062f4c(void *a0, unsigned short a1, int a2);
extern void Gt2_AppendBytes(void *dst, void *src, unsigned int len);
extern void func_02061464(void *self, int val);
extern void func_020613f0(void *self, int val);

int Gt2_BeginReliableMessage(obj_02062eec_t *o, int mode, int need, int *out) {
    if (func_020614bc(o->buf) < need) {
        if (func_02064338(o) == 0) {
            return 0;
        }
        *out = 1;
        return 1;
    }
    if (func_02062f4c(o, o->seq, need) == 0) {
        if (func_02064338(o) == 0) {
            return 0;
        }
        *out = 1;
        return 1;
    }
    Gt2_AppendBytes(o->buf, data_02101450, 2);
    func_02061464(o->buf, (unsigned char)mode);
    func_020613f0(o->buf, o->seq++);
    func_020613f0(o->buf, o->id);
    *out = 0;
    return 1;
}
