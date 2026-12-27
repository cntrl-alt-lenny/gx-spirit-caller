typedef struct {
    char pad0[2];
    unsigned short bit0 : 1;
    unsigned short pad1 : 5;
    unsigned short field6_6 : 6;
    unsigned short pad12 : 4;
} S021f754c;

extern int Ov002_GetHandSendCostCount(S021f754c *);
extern void Ov002_RequestSendHandAsCost(int player, int count, int monstersOnly, int spellsOnly);

int Ov002_StartSpellReproduction(S021f754c *p) {
    int result;
    if (p->field6_6 != 0x23) {
        result = Ov002_GetHandSendCostCount(p);
        if (result > 0) {
            Ov002_RequestSendHandAsCost(p->bit0, result, 0, 1);
        }
    }
    return 1;
}
