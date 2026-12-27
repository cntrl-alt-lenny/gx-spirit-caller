typedef struct {
    char pad[0x108];
    int x108;
} Conn;
typedef struct { int words[8]; } Result;
typedef void (*ResultCb)(Conn **pp, Result *res, void *user);
extern void Gpi_SetErrorString(void *context, char *message);
extern int func_020596d0(Conn **pp, char *name, char *text, char *path, char *extra, char *e,
        char *f, int g, int mode, int flag, int active, ResultCb callback, void *user);
extern char data_020ffb74[];
extern char data_020ffc5c[];
int func_02055dec(Conn **pp, char *a, char *b, int c, int d, ResultCb cb, void *user) {
    Conn *p;
    if (pp == 0 || (p = *pp) == 0) return 2;
    if (a == 0 || *a == 0) return 2;
    if (b == 0 || *b == 0) return 2;
    if (cb == 0) {
        Gpi_SetErrorString(pp, data_020ffb74);
        return 2;
    }
    if (p->x108 != 0) {
        Result result = {0};
        cb(pp, &result, user);
        return 0;
    }
    return func_020596d0(pp, data_020ffc5c, data_020ffc5c, data_020ffc5c, data_020ffc5c, a, b, 0, c, 0, d, cb, user);
}
