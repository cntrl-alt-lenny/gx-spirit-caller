typedef struct {
    int            f0;
    unsigned short f4;
    char           _6[0x2];
    int            f8;
    char           _c[0x7c];
    int            f88;
} obj_02062280_t;

extern int Gt2_SendDatagram(int self, int addr, int port, int buf, int len);
extern int Gs_GetMilliseconds(void);

int func_02062280(obj_02062280_t *o, int a, int b) {
    if (Gt2_SendDatagram(o->f8, o->f0, o->f4, a, b) == 0) {
        return 0;
    }
    o->f88 = Gs_GetMilliseconds();
    return 1;
}
