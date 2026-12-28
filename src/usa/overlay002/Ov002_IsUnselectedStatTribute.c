/* Ov002_IsUnselectedStatTribute: guard via Ov002_FitsSlotTributeByStats(a,b,c), then test bit c
 * of a[b+6] and return the inverse as a bool. */
struct Ov002Effect;
extern int Ov002_FitsSlotTributeByStats(struct Ov002Effect *effect, int player, int slot);

int Ov002_IsUnselectedStatTribute(void *a, int b, int c) {
    int r;
    if (!Ov002_FitsSlotTributeByStats(a, b, c)) return 0;
    r = 1;
    if (*(unsigned short *)((char *)a + (b + 2) * 2 + 8) & (1 << c)) r = 0;
    return r;
}
