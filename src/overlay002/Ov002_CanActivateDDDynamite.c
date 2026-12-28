/* Ov002_CanActivateDDDynamite: C-39f (1-bit0)-indexed 0x868-table -> v != 0. */
typedef unsigned short u16;
struct S0220a1dc { u16 f0; u16 bit0:1; u16 rest:15; };
extern char gOv002_Duel_RemovedCounts[];
int Ov002_CanActivateDDDynamite(struct S0220a1dc *self) {
    int v = *(int *)(gOv002_Duel_RemovedCounts + ((1 - self->bit0) & 1) * 0x868);
    return v != 0;
}
