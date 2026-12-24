#include "../game/ov002_duel.h"

typedef struct { unsigned short id; unsigned short side:1; } Card;

extern int data_ov002_022cdba8[];
extern int Card_GetAttack(int unused0);
extern int Card_GetDefence(int id);
extern int func_ov002_021b9ac0(Ov002CardWord *p);
extern int Ov002_CountMonsters(int arg0);
extern int Ov002_CountFreeMonsterZones(int arg0);
extern int Ov002_CanSpecialSummon(int a);
extern int func_ov002_0223b378(int key);
extern int func_ov002_0223bbc4(int arg0, int arg1, int *arg2);
extern int Ov002_ListCards(int ctx, int card_id, int arg2);
extern int Ov002_EffectFitsSlot(int a0, int a1, int a2);
int Ov002_AiUsesDeFusion(Card *card) {
    int i;
    if (Ov002_CanSpecialSummon(card->side) == 0) return 0;
    if (Ov002_CountMonsters(1-card->side) != 0) return 0;
    for (i=0; i<=4; i++) {
        if (Ov002_EffectFitsSlot((int)card, card->side, i)) {
            if (func_ov002_021b9ac0(&data_ov002_022cf08c.players[card->side & 1].slots[i].card)) {
                Ov002Player *base = &data_ov002_022cf08c.players[card->side & 1];
                unsigned flags = base->slots[i].flags;
                if (((flags>>22)&1)+((flags>>23)&1)) {
                    unsigned v = *(u32 *)&base->slots[i].card;
                    int id = base->slots[i].card.id;
                    int pos = ((v<<2)>>24)*2+((v<<18)>>31);
                    int n = func_ov002_0223b378(id);
                    int a = Card_GetAttack(id);
                    if (a >= Card_GetDefence(id)) {
                        if (Ov002_CountFreeMonsterZones(card->side)+1 >= n) {
                            if (n == Ov002_ListCards(card->side,card->id,pos)) {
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
