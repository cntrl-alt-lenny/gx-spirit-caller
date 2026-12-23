#include "../game/ov002_duel.h"

typedef struct { unsigned short id; unsigned short side:1; } Card;

extern int data_ov002_022cdba8[];
extern int func_0202b89c(int unused0);
/* The original passes the card ID despite the current void definition. */
extern int func_0202b8cc(int id);
extern int func_ov002_021b9ac0(Ov002CardWord *p);
extern int func_ov002_021bbe70(int arg0);
extern int func_ov002_021bc538(int arg0);
extern int func_ov002_021ca1d8(int a);
extern int func_ov002_0223b378(int key);
extern int func_ov002_0223bbc4(int arg0, int arg1, int *arg2);
extern int func_ov002_022535a4(int ctx, int card_id, int arg2);
extern int func_ov002_022574e0(int a0, int a1, int a2);
int func_ov002_02291898(Card *card) {
    int i;
    if (func_ov002_021ca1d8(card->side) == 0) return 0;
    if (func_ov002_021bbe70(1-card->side) != 0) return 0;
    for (i=0; i<=4; i++) {
        if (func_ov002_022574e0((int)card, card->side, i)) {
            if (func_ov002_021b9ac0(&data_ov002_022cf08c.players[card->side & 1].slots[i].card)) {
                Ov002Player *base = &data_ov002_022cf08c.players[card->side & 1];
                unsigned flags = base->slots[i].flags;
                if (((flags>>22)&1)+((flags>>23)&1)) {
                    unsigned v = *(u32 *)&base->slots[i].card;
                    int id = base->slots[i].card.id;
                    int pos = ((v<<2)>>24)*2+((v<<18)>>31);
                    int n = func_ov002_0223b378(id);
                    int a = func_0202b89c(id);
                    if (a >= func_0202b8cc(id)) {
                        if (func_ov002_021bc538(card->side)+1 >= n) {
                            if (n == func_ov002_022535a4(card->side,card->id,pos)) {
                                if (func_ov002_0223bbc4(id,n,data_ov002_022cdba8)) return 1;
                            }
                        }
                    }
                }
            }
        }
    }
    return 0;
}
