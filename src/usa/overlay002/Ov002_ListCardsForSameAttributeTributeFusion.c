#include "../game/ov002_effect_steps.h"

extern unsigned int Card_GetAttribute(int id);
extern int func_020307b4(int id);
extern int func_02030b30(int);
extern int Ov002_CardHasAttribute(int, int);
extern int Ov002_CanTribute(int self, int player, int slot);
extern int func_ov002_021ca310(int, int);
extern int Ov002_SlotMatchesFusionRequirement(int, int, int);
extern int Ov002_GetFusionMaterialCount(int fusionId);
extern int Ov002_GetFusionMaterialRequirement(int key, int idx);

void Ov002_ListCardsForSameAttributeTributeFusion(int player, int effectId, int unusedFilter) {
    int slots[10];
    int req[3];
    int n = 0;
    int a, b;
    int hits;
    Ov002CardWord *p;
    Ov002Player *s;
    unsigned int i;
    int id, j, k, c;

    for (a = 0; a < 2; a++) {
        for (b = 0; b <= 4; b++) {
            if (Ov002_CanTribute(player, a, b) != 0) {
                if (a == player || SLOT(a, b).faceUp != 0) {
                    slots[n++] = (unsigned short)((unsigned char)a | ((unsigned char)b << 8));
                }
            }
        }
    }
    i = 0;
    if (!(i < DUEL.players[player & 1].extraCount)) {
        return;
    }
    s = &DUEL.players[player & 1];
    p = s->extra;
    do {
        id = p->id;
        if (func_020307b4(id) != 0 && func_02030b30(id) != 0 && Ov002_CardHasAttribute(id,
                Card_GetAttribute(effectId)) != 0 && func_ov002_021ca310(player, id) != 0) {
            c = Ov002_GetFusionMaterialCount(id);
            hits = 0;
            for (k = 0; k < c; k++) {
                req[k] = Ov002_GetFusionMaterialRequirement(id, k);
            }
            for (j = 0; j < n; j++) {
                for (k = 0; k < c; k++) {
                    if (req[k] != 0 && Ov002_SlotMatchesFusionRequirement(req[k], (unsigned char)slots[j],
                            (unsigned char)((unsigned short)slots[j] >> 8)) != 0) {
                        req[k] = 0;
                        hits++;
                        break;
                    }
                }
            }
            if (hits + 1 >= c) {
                Ov002_AddToCardList(player, EXTRA_DECK, i);
            }
        }
        i++;
        p++;
    } while (i < s->extraCount);
}
