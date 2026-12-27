typedef struct {
    char pad0[0x198];
    int value;
    char pad19c[0x58];
    char buffer[0x23c];
} Context;

extern void Gpi_CopyString(char *dst, char *src, int capacity);
extern int Gpi_AppendInt(void *context, void *dst, int unused2);
extern int Gpi_AppendString(void *context, void *buffer, char *text);
extern char data_020fff0c[];
extern char data_020ffea4[];
extern char data_020fff14[];
extern char data_020fff18[];
extern char data_020ffec0[];

int func_02056bc0(Context **pp, int a1, int a2, char *src) {
    char buf[0xdb4];
    Context *p = *pp;
    Gpi_CopyString(buf, src, 0xdad);
    Gpi_AppendString(pp, p->buffer, data_020fff0c);
    Gpi_AppendInt(pp, p->buffer, a2);
    Gpi_AppendString(pp, p->buffer, data_020ffea4);
    Gpi_AppendInt(pp, p->buffer, p->value);
    Gpi_AppendString(pp, p->buffer, data_020fff14);
    Gpi_AppendInt(pp, p->buffer, a1);
    Gpi_AppendString(pp, p->buffer, data_020fff18);
    Gpi_AppendString(pp, p->buffer, buf);
    Gpi_AppendString(pp, p->buffer, data_020ffec0);
    return 0;
}
