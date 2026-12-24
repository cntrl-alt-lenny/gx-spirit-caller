#include "../game/ov002_duel.h"

struct Arg { unsigned short id; unsigned short side:1; unsigned short pad:13; unsigned short other:1; unsigned short top:1; };
struct Global { char pad[0x5a8]; int state; };
struct Record { unsigned int card:13; unsigned int bit:1; unsigned int pad:8; unsigned int value:8; unsigned int top:2; };
extern struct Global data_ov002_022ce1a8;

extern int data_ov002_022cd664[];
extern void func_ov002_021ae320(int a, int b);
extern int func_ov002_021ae3dc(int self, int idx);
extern void Ov002_OpenCardList(int a, int b, int c, int d);
extern int *Ov002_GetChosenListCard(void);
extern int func_ov002_021ca360(int arg0, int arg1);
extern int Ov002_AddDeckCardToHand(int a, int b);
extern void Ov002_QueueDeckShuffle(int arg0);
extern int func_ov002_021ff2cc(struct Arg *p, int unused1);
extern int func_ov002_0223f5dc(struct Arg *p);
extern int Ov002_ListCards(int ctx, int card_id, int arg2);
extern void func_ov002_0226af64(int arg0);
extern void func_ov002_0227acc8(int side, void *p, int c, int d);
int func_ov002_022368d0(struct Arg *p, int unused) {
    int side = p->side ^ p->other;
    struct Record *r;
    switch (data_ov002_022ce1a8.state) {
    case 0x80:
        if (Ov002_ListCards(side, p->id, func_ov002_0223f5dc(p)) == 0) {
            func_ov002_021ae320(side, 0x15);
            return 0x78;
        } else {
            func_ov002_021ae320(side, 0x5e);
            return 0x7e;
        }
    case 0x7e:
        Ov002_OpenCardList(side, 6, p->id, func_ov002_0223f5dc(p));
        return 0x7d;
    case 0x7d:
        if (func_ov002_021ff2cc(p, unused) != 0 && func_ov002_021ca360(side, ((struct Record *)Ov002_GetChosenListCard())->card) != 0) {
            if (data_ov002_022cd664[side] == 1) {
                data_ov002_022cf08c.dialogResult = ((struct Record *)Ov002_GetChosenListCard())->card == 0x18aa;
            } else {
                r = (struct Record *)Ov002_GetChosenListCard();
                func_ov002_021ae3dc(0x35, ((struct Record *)Ov002_GetChosenListCard())->value * 2 + r->bit);
            }
            return 0x7c;
        } else {
            data_ov002_022cf08c.dialogResult = 0;
            return 0x7c;
        }
    case 0x7c:
        if (data_ov002_022cf08c.dialogResult != 0) {
            func_ov002_0227acc8(side, Ov002_GetChosenListCard(), 1, (unsigned int)p->id << 16);
        } else {
            Ov002_AddDeckCardToHand(side, (int)Ov002_GetChosenListCard());
        }
        return 0x64;
    case 0x78:
        func_ov002_0226af64(1 - side);
        return 0x64;
    case 0x64:
        Ov002_QueueDeckShuffle(side);
        return 0;
    }
    return 0;
}
