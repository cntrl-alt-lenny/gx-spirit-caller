typedef struct {
    int            f0;
    unsigned short f4;
    char           _6[0x2];
    int            f8;
    unsigned short fc;
    char           _e[0x2];
    int            f10;
    unsigned char  f14;
    unsigned char  f15;
    char           _16[0x2];
    void          *table;
    int            f1c;
    int            f20;
} rec_020684c8_t;

extern rec_020684c8_t *GsMem_Alloc(int size);
extern void GsMem_Free(void *block);
extern void *GsHash_CreateTable(int elemSize, int count, int capacity, int (*cb1)(int *,
        unsigned int),
                           int (*cb2)(int *, int *), void (*extra)(void *));
extern int func_02068520(int *p, unsigned int divisor);
extern int func_0206850c(int *a, int *b);
extern void func_02068530(void *self);

rec_020684c8_t *GsServer_CreateRecord(int unused, int a, unsigned short b) {
    rec_020684c8_t *r = GsMem_Alloc(sizeof(rec_020684c8_t));

    if (r == 0) {
        return 0;
    }
    r->table = GsHash_CreateTable(8, 8, 4, func_02068520, func_0206850c, func_02068530);
    if (r->table == 0) {
        GsMem_Free(r);
        return 0;
    }
    r->f14 = 0;
    r->f15 = 0;
    r->f20 = 0;
    r->f1c = 0;
    r->f10 = 0;
    r->f0 = a;
    r->f4 = b;
    r->f8 = 0;
    r->fc = 0;
    return r;
}
