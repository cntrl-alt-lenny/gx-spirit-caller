struct Ov002Card { unsigned short id; unsigned short player : 1; unsigned short kind : 5; unsigned short : 10; };

extern char data_ov002_022cf1a8[];
extern int Ov002_CountFreeMonsterZones(int a);
extern int Ov002_FindFreeSpellZone(int self);

int Ov002_CanActivateCocoonOfEvolution(struct Ov002Card *arg0) {
    if ((*(unsigned int *)(data_ov002_022cf1a8 + (arg0->player & 1) * 0x868) >> 17) & 1) {
        return 0;
    }
    if (Ov002_CountFreeMonsterZones(arg0->player) == 0) {
        return 0;
    }
    if (arg0->kind > 10) {
        if (Ov002_FindFreeSpellZone(arg0->player) < 0) {
            return 0;
        }
    }
    return 1;
}
