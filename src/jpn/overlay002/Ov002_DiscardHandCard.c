/* Ov002_DiscardHandCard: for arg1 >= 0, post via Ov002_QueueHandCardDeparture with the
 * Ov002_GetCardWord
 * lookup, passing (arg2 != 0) as a flag. */
extern int Ov002_GetCardWord(void *arg0, int kind, int arg1);
extern void Ov002_QueueHandCardDeparture(void *arg0, int b, int c, int d, int e, int f);

void Ov002_DiscardHandCard(void *arg0, int arg1, int arg2) {
    if (arg1 < 0)
        return;
    Ov002_QueueHandCardDeparture(arg0, Ov002_GetCardWord(arg0, 0xB, arg1),
                        (arg2 != 0) ? 1 : 0, 0xE, 1, 0);
}
