typedef struct {
    char pad[0x1a4];
    struct { int a, b; } entries[6];
} Conn;
extern void Gpi_SetErrorString(int *context, int message);
extern char data_020ffd40[];
int Gp_SetCallback(Conn **pp, int index, int a, int b) {
    Conn *p;
    if (pp == 0 || (p = *pp) == 0) return 2;
    if (index < 0 || index >= 6) {
        Gpi_SetErrorString((int *)pp, (int)data_020ffd40);
        return 2;
    }
    p->entries[index].a = a;
    p->entries[index].b = b;
    return 0;
}
