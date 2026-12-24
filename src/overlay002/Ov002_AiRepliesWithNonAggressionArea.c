/* Ov002_AiRepliesWithNonAggressionArea: gate on func_ov002_02281a74(b0); then require
 * func_ov002_02281760(self,!b0,0)==0; result is Ov002_CountMonsters(!b0)<2. */
struct SelfB0 {
    unsigned short _pad0;
    unsigned short b0 : 1;
};

extern int func_ov002_02281a74(int b0);
extern int func_ov002_02281760(void *self, int notB0, int zero);
extern int Ov002_CountMonsters(int notB0);

int Ov002_AiRepliesWithNonAggressionArea(void *self) {
    struct SelfB0 *s = (struct SelfB0 *)self;

    if (func_ov002_02281a74(s->b0) == 0)
        return 0;
    if (func_ov002_02281760(self, 1 - s->b0, 0) != 0)
        return 0;

    return Ov002_CountMonsters(1 - s->b0) < 2;
}
