/* Ov002_CanRemoveFromGrave: bail if the opponent has Ov002_CountActiveCardsOf(0x1480), or if a
 * Ov002_CountActiveCards(0x159D) flag is set while arg1 lacks Ov002_CountActiveCardsOf(0x158B);
 * else 1. */
extern int Ov002_CountActiveCardsOf(int player, int code, int arg);
extern int Ov002_CountActiveCards(int code);

int Ov002_CanRemoveFromGrave(int arg0, int arg1) {
    if (Ov002_CountActiveCardsOf(1 - arg0, 0x1480, -1) != 0)
        return 0;
    if (Ov002_CountActiveCards(0x159D) != 0 && Ov002_CountActiveCardsOf(arg1, 0x158B, -1) == 0)
        return 0;
    return 1;
}
