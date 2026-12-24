/* Ov002_AiRepliesWithRoyalDecree: sibling of Ov002_AiRepliesWithImperialOrder (cmp #23).
 *
 * Same shape, helper != 23 check.
 */

struct F0228aba0_Self {
    unsigned short pad0;
};

struct F0228aba0_Arg {
    unsigned short f0;
};

extern int Card_GetType(unsigned short f0);
extern int func_ov002_0228a864(struct F0228aba0_Self *self, struct F0228aba0_Arg *arg1);

int Ov002_AiRepliesWithRoyalDecree(struct F0228aba0_Self *self, struct F0228aba0_Arg *arg1) {
    if (arg1 == 0) return 0;
    if (Card_GetType(arg1->f0) != 23) return 0;
    return func_ov002_0228a864(self, arg1);
}
