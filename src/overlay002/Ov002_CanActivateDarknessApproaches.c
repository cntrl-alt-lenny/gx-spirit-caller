typedef struct {
    unsigned short pad0;
    unsigned short side : 1;
    unsigned short pad1 : 5;
    unsigned short kind : 6;
    unsigned short pad2 : 4;
    unsigned short pad3 : 6;
    unsigned short val : 9;
    unsigned short pad4 : 1;
} Card;

extern int Ov002_CountActiveCards(int id);
extern int Ov002_HasDiscardCostCards(int player, int count, int excludedCopy, int monstersOnly,
        int spellsOnly);

int Ov002_CanActivateDarknessApproaches(Card *p) {
    if (Ov002_CountActiveCards(0x135d) != 0) {
        return 0;
    }
    if (p->kind != 0x23) {
        if (Ov002_HasDiscardCostCards(p->side, 2, p->val, 0, 0) == 0) {
            return 0;
        }
    }
    return 1;
}
