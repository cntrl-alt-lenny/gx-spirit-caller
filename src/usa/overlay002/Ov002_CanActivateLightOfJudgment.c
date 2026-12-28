#include "../game/ov002_effect.h"

extern char gOv002_HandCounts[];
extern int Ov002_CountFaceUpCards(int cardId);

extern int Ov002_CanActivateWithListableOtherHandCard(Ov002Effect *effect,
        Ov002Effect *unusedContext);

int Ov002_CanActivateLightOfJudgment(Ov002Effect *p, Ov002Effect *b) {
    if (Ov002_CountFaceUpCards(0x175e) == 0) {
        return 0;
    }
    if (Ov002_CanActivateWithListableOtherHandCard(p, b) != 0) {
        int player = (1 - p->player) & 1;
        if (*(int *)(gOv002_HandCounts + player * 0x868) != 0) {
            return 2;
        }
        return 1;
    }
    return 0;
}
