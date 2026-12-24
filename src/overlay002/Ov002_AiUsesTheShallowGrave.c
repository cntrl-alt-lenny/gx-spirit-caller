/* Ov002_AiUsesTheShallowGrave: compare a candidate's stat (Card_GetAttack/
 * Card_GetDefence, id from Ov002_GetChosenListCard()&0x1fff) against a
 * per-side max computed via func_ov002_02280a1c's two out-params,
 * gated by func_ov002_022806a4's side check; Card_GetFrame tiebreak.
 */

typedef struct {
    unsigned short id;
    unsigned short side : 1;
} Ov002022935a0Thing;

typedef struct {
    unsigned int id : 13;
} Ov002021afb74Ret;

extern int func_ov002_022806a4(int side, int a, int b);
extern Ov002021afb74Ret *Ov002_GetChosenListCard(void);
extern int Card_GetAttack(int id);
extern int Card_GetDefence(int id);
extern int Card_GetFrame(int id);
extern void func_ov002_02280a1c(int side, int *out2, int *out1, int d);

int Ov002_AiUsesTheShallowGrave(Ov002022935a0Thing *p) {
    int r4 = 0;
    int id;
    int b, a;

    if (func_ov002_022806a4(1 - p->side, p->id, 0) >= 0) {
        id = Ov002_GetChosenListCard()->id;
        if (Card_GetAttack(id) > Card_GetDefence(id)) {
            r4 = Card_GetAttack(id);
        } else {
            r4 = Card_GetDefence(id);
        }
    }

    if (func_ov002_022806a4(p->side, p->id, 0) < 0) {
        goto ret0;
    }

    id = Ov002_GetChosenListCard()->id;
    func_ov002_02280a1c(1 - p->side, &b, &a, 0);
    if (r4 <= ((b > a) ? b : a)) {
        r4 = (b > a) ? b : a;
    }

    if (Card_GetAttack(id) > 0x6a4) {
        if (Card_GetDefence(id) >= r4) goto ret1;
    }
    if (Card_GetFrame(id) != 1) goto ret0;

ret1:
    return 1;
ret0:
    return 0;
}
