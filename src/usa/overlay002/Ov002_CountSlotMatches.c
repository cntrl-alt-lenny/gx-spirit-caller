/* Ov002_CountSlotMatches: pattern 9 sibling — 3-arg counting loop, 11 iters. */
extern int Ov002_SlotMatchesCardId(int self, int i, int arg2);

int Ov002_CountSlotMatches(int self, int arg2) {
    int i;
    int count = 0;
    for (i = 0; i <= 10; i++) {
        if (Ov002_SlotMatchesCardId(self, i, arg2)) count++;
    }
    return count;
}
