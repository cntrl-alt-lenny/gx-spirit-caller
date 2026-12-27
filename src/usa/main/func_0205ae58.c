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
extern char data_021008cc[];
extern char data_021008e4[];
extern char data_021006dc[];

int func_0205ae58(Session **pp, void *out) {
    Session *s = *pp;

    if (s->x448 > 0) {
        Gpi_AppendString(pp, out, data_021008cc);
        Gpi_AppendInt(pp, out, s->x198);
        Gpi_AppendString(pp, out, s->x440);
        Gpi_AppendString(pp, out, data_021006dc);
        s->x448 = 0;
    }
    if (s->x458 > 0) {
        Gpi_AppendString(pp, out, data_021008e4);
        Gpi_AppendInt(pp, out, s->x198);
        Gpi_AppendString(pp, out, s->x450);
        Gpi_AppendString(pp, out, data_021006dc);
        s->x458 = 0;
    }
    return 0;
}
