typedef struct {
    int v[4];
} quad_02062320_t;

typedef struct {
    char            _0[0xc];
    int             state;
    char            _10[0x4];
    int             f14;
    char            _18[0x10];
    quad_02062320_t f28;
} obj_02062320_t;

extern int Gt2_SendAcceptance(obj_02062320_t *o);

int Gt2_AcceptConnection(obj_02062320_t *o, quad_02062320_t *src) {
    if (o->f14 != 0) {
        o->f14 = 0;
        return 0;
    }
    o->f14 = 0;
    if (o->state != 4) {
        return 0;
    }
    Gt2_SendAcceptance(o);
    o->state = 5;
    if (src != 0) {
        o->f28 = *src;
    }
    return 1;
}
