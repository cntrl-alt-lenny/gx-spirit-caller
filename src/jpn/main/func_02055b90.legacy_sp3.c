typedef struct {
    char _pad0[0x108];
    int x108;
    char _pad10c[0xcc];
    int x1d8;
} Conn;

extern void func_0205ff4c(void *p, char *msg);
extern int func_0205a118(Conn **pp, int command, char *value);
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
        func_0205ff4c(pp, data_020ffb30);
        return 2;
    }
    return func_0205a118(pp, command, value);
}
