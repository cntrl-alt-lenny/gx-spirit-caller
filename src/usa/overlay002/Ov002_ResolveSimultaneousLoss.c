#include "../game/ov002_duel.h"

typedef struct {
    unsigned short bit0 : 1;
    unsigned short unused : 15;
} halfword_bit0_t;

extern void Ov002_BeginEventGroup(void);
extern void Ov002_SendDeckTopToGrave(int x, int one, int match);
extern void Ov002_EndEventGroup(void);

struct Ov002Effect;
int Ov002_ResolveSimultaneousLoss(struct Ov002Effect *a) {
    halfword_bit0_t *h = (halfword_bit0_t *)((char *)a + 2);
    int i;
    Ov002_BeginEventGroup();
    for (i = 0; i < 2; i++) {
        int x = gOv002_Duel.turnPlayer ^ i;
        int match = (x == h->bit0) ? 0 : 1;
        Ov002_SendDeckTopToGrave(x, 1, match);
    }
    Ov002_EndEventGroup();
    return 0;
}
