typedef struct {
    unsigned char b[5];
    char          _pad[0x800 - 5];
    int           f_800;
} obj_02066ea0_t;

typedef struct {
    int           sock;
    char          _4[0x80];
    unsigned char id[0x2c];
    int           fb0;
    char          _b4[0x18];
    char          addr[8];
} conn_02066224_t;

extern void func_02066e2c(obj_02066ea0_t *dst, unsigned char tag, const unsigned char *src);
extern int Gs_SendDatagram(int sock, void *buf, int len, int flags, void *to, int tolen);
extern int Gs_GetMilliseconds(void);

void func_020661b0(conn_02066224_t *c) {
    obj_02066ea0_t pkt;

    pkt.f_800 = 0;
    func_02066e2c(&pkt, 8, c->id);
    Gs_SendDatagram(c->sock, &pkt, pkt.f_800, 0, c->addr, 8);
    c->fb0 = Gs_GetMilliseconds();
}
