#include "../game/ov002_effect.h"

extern char gOv002_Duel_DeckCount[];
extern void Ov002_RemoveDeckTopFromPlay(int a, int b, int c);

int Ov002_StartRemoveThreeFromDeckTop(Ov002Effect *p) {
    int idx = p->player & 1;
    if (*(unsigned int *)(gOv002_Duel_DeckCount + idx * 0x868) >= 3) {
        Ov002_RemoveDeckTopFromPlay(p->player, 3, 0);
        p->targets[2] = 1;
    }
    return 1;
}
