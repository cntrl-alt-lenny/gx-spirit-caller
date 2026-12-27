#include "game/ov002_areas.h"

typedef struct S {
    int pad0[2];
    int f8;
    int fc;
    int f10;
    int pad14[8];
    int f34;
} S;

extern int Card_IsEffectMonster(int id);
extern int Card_GetFlipKind(int id);
extern int Ov002_SlotHasEffect(int player, int slot, int effectId);
extern int Ov002_CountActiveCards(int id);
extern int Ov002_IsCardProhibited(int, int);

int func_ov002_021bacd0(S *p) {
    if (Card_IsEffectMonster(p->f10) != 0) {
        if (p->f34 != 0) return 0;
        if (Ov002_CountActiveCards(0x166c) != 0) return 0;
        if (p->f8 != 0) {
            if (Ov002_SlotHasEffect(0, PLAYER_EFFECTS, 0x12bf) != 0) return 0;
        }
        if (Card_GetFlipKind(p->f10) == 1) {
            if (Ov002_CountActiveCards(0x148e) != 0) return 0;
            if (Ov002_CountActiveCards(0x14da) != 0) return 0;
        }
        if (Ov002_IsCardProhibited(p->f10, p->fc) != 0) return 0;
    }
    return 1;
}
