typedef struct {
    char _pad0[0x198];
    int x198;
    char _pad19c[0x2a4];
    char *x440;
    char _pad444[0x4];
    int x448;
    char _pad44c[0x4];
    char *x450;
    char _pad454[0x4];
    int x458;
} Session;

extern int Gpi_AppendString(void *context, void *buffer, char *text);
extern int Gpi_AppendInt(void *context, void *dst, int a2);
extern char data_021009ac[];
extern char data_021009c4[];
extern char data_021007bc[];

int func_0205aecc(Session **pp, void *out) {
    Session *s = *pp;

    if (s->x448 > 0) {
        Gpi_AppendString(pp, out, data_021009ac);
        Gpi_AppendInt(pp, out, s->x198);
        Gpi_AppendString(pp, out, s->x440);
        Gpi_AppendString(pp, out, data_021007bc);
        s->x448 = 0;
    }
    if (s->x458 > 0) {
        Gpi_AppendString(pp, out, data_021009c4);
        Gpi_AppendInt(pp, out, s->x198);
        Gpi_AppendString(pp, out, s->x450);
        Gpi_AppendString(pp, out, data_021007bc);
        s->x458 = 0;
    }
    return 0;
}
