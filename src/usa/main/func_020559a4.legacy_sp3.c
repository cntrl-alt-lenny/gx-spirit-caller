typedef struct {
    char _pad0[0x100];
    int x100;
    char _pad1[4];
    int x108;
    char _pad2[0xcc];
    int x1d8;
} Conn;

extern int func_020569e4(Conn **pp, int key);
extern void Gpi_SetErrorString(void *context, char *message);
extern char data_020ffb30[];

int func_020559a4(Conn **pp, int key) {
    Conn *c;
    if (pp == 0 || (c = *pp) == 0) {
        return 2;
    }
    if (c->x108 != 0) {
        return 0;
    }
    if (c->x1d8 == 4) {
        Gpi_SetErrorString(pp, data_020ffb30);
        return 2;
    }
    return func_020569e4(pp, key);
}
