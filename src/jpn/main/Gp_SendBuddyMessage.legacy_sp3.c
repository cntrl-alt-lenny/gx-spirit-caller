typedef struct {
    char _pad0[0x108];
    int x108;
    char _pad10c[0xcc];
    int x1d8;
} Conn;

extern void Gpi_SetErrorString(void *context, char *message);
extern int Gpi_RouteBuddyMessage(Conn **pp, int key, int a2, char *text);
extern char gGpiDisconnectedError[];
extern char gGpInvalidMessageError[];

int Gp_SendBuddyMessage(Conn **pp, int a1, char *a2) {
    Conn *c;

    if (pp == 0 || (c = *pp) == 0) {
        return 2;
    }
    if (c->x108 != 0) {
        return 0;
    }
    if (c->x1d8 == 4) {
        Gpi_SetErrorString(pp, gGpiDisconnectedError);
        return 2;
    }
    if (a2 == 0) {
        Gpi_SetErrorString(pp, gGpInvalidMessageError);
        return 2;
    }
    return Gpi_RouteBuddyMessage(pp, a1, 1, a2);
}
