typedef struct {
    char pad[0x1a4];
    struct { int a, b; } entries[6];
} Conn;
extern void Gpi_SetErrorString(int *p, int b);
extern char data_020ffc60[];
int func_02055f10(Conn **pp, int index, int a, int b) {
    Conn *p;
    if (pp == 0 || (p = *pp) == 0) return 2;
    if (index < 0 || index >= 6) {
        Gpi_SetErrorString((int *)pp, (int)data_020ffc60);
        return 2;
    }
    p->entries[index].a = a;
    p->entries[index].b = b;
    return 0;
}
