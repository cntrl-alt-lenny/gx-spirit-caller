struct S {
    char pad[0x69c];
    int f69c;
    int f6a0;
    int f6a4;
    int ambiguousMatches;
    int f6ac;
    int f6b0;
    int materialCodes[5];
};
extern struct S data_ov002_022ce288;
extern int data_ov002_022ce93c[];
extern int Ov002_CardMatchesFusionRequirement(int arg0, int arg1);
extern int Card_IsFusionSubstitute(int card);

int Ov002_MatchFusionMaterialCard(int cardId, int use)
{
    int i;
    int last = -1;
    int count = 0;
    int extra = 0;
    int key = data_ov002_022ce288.f69c;
    int n = data_ov002_022ce288.f6a4;
    int value;
    if (key == 0x1a4e && use == 2) {
        n = 2;
        data_ov002_022ce288.materialCodes[1] = 7;
    }




    for (i = 0; i < n; i++) {
        value = data_ov002_022ce288.materialCodes[i];
        if (Ov002_CardMatchesFusionRequirement(value, cardId)) {
            last = i;
            count++;
        } else if (value > 0x14 && data_ov002_022ce288.f6b0 == 0) {
            if (Card_IsFusionSubstitute(cardId)) {
                last = i;
                count++;
                extra++;
            }
        }
    }
    if (count != 0) {
        if (use != 0) {
            if (count > 1) {
                data_ov002_022ce288.ambiguousMatches++;
                if (count == extra)
                    data_ov002_022ce288.f6b0 = 1;
            } else {
                data_ov002_022ce93c[last] = 0;
                if (extra != 0)
                    data_ov002_022ce288.f6b0 = 1;
            }
        }
        return 1;
    }
    return 0;
}









