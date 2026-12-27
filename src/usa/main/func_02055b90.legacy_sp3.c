typedef struct {
    char _pad0[0x108];
    int x108;
    char _pad10c[0xcc];
    int x1d8;
} Conn;

extern void Gpi_SetErrorString(void *context, char *message);
extern int Gpi_SetProfileTextField(Conn **self, int key, char *value);
extern char data_020ffb30[];

int func_02055b90(Conn **pp, int command, char *value) {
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
    return Gpi_SetProfileTextField(pp, command, value);
}
