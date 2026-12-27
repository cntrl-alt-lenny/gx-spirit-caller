extern char data_ov002_022cf098[];
extern int Ov002_CountFaceUpCards(int a);

typedef struct {
    unsigned short pad;
    unsigned short side : 1;
} Card;

extern int Ov002_CanActivateWithListableOtherHandCard(Card *effect, int b);

int Ov002_CanActivateLightOfJudgment(Card *p, int b) {
    if (Ov002_CountFaceUpCards(0x175e) == 0) {
        return 0;
    }
    if (Ov002_CanActivateWithListableOtherHandCard(p, b) != 0) {
        int player = (1 - p->side) & 1;
        if (*(int *)(data_ov002_022cf098 + player * 0x868) != 0) {
            return 2;
        }
        return 1;
    }
    return 0;
}
