extern char gOv002_HandCounts[];
extern int Ov002_CountFaceUpCards(int a);

typedef struct {
    unsigned short pad;
    unsigned short side : 1;
} Card;

struct Ov002Effect;
extern int Ov002_CanActivateWithListableOtherHandCard(Card *effect, struct Ov002Effect *b);

int Ov002_CanActivateLightOfJudgment(Card *p, struct Ov002Effect *b) {
    if (Ov002_CountFaceUpCards(0x175e) == 0) {
        return 0;
    }
    if (Ov002_CanActivateWithListableOtherHandCard(p, b) != 0) {
        int player = (1 - p->side) & 1;
        if (*(int *)(gOv002_HandCounts + player * 0x868) != 0) {
            return 2;
        }
        return 1;
    }
    return 0;
}
