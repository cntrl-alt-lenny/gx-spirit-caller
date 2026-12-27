typedef struct {
    unsigned short id;
    unsigned short a : 1;
    unsigned short pad0 : 5;
    unsigned short kind : 6;
    unsigned short pad1 : 4;
    unsigned short pad2 : 6;
    unsigned short b : 9;
    unsigned short pad3 : 1;
} S02204550;

extern int Ov002_GetHandSendCostCount(S02204550 *);
extern int Ov002_HasSendableHandCost(int player, int remaining, int excluded, int check, int kind);
extern int Ov002_CountListableCards(int player, int card, int filter);

int Ov002_CanActivateSpellReproduction(S02204550 *p)
{
    if (p->kind != 0x23) {
        if (!Ov002_HasSendableHandCost(p->a, Ov002_GetHandSendCostCount(p), p->b, 0, 1)) {
            return 0;
        }
    }
    return Ov002_CountListableCards(p->a, p->id, 0) > 0;
}
