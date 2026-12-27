/* func_ov002_021ba4ec: query func_ov002_021ba38c into a local; if it found
 * something, hand the local to Ov002_AddToHand, else return 0. */
extern int func_ov002_021ba38c(int player, int index, int *out);
extern int Ov002_AddToHand(int a, int *out);
int func_ov002_021ba4ec(int arg0) {
    int local;
    int r = func_ov002_021ba38c(arg0, 0, &local);
    if (r == 0)
        return r;
    return Ov002_AddToHand(arg0, &local);
}
