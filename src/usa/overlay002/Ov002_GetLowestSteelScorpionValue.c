/* Ov002_GetLowestSteelScorpionValue: min-cost query — walk player arg0/arg1's node list via
 * Ov002_FindSlotNodeWhere, clamping a 0x10000 accumulator through the
 * func_ov002_021b9cc4 callback, and return the resulting u16. */
extern int Ov002_FindSlotNodeWhere(int player, int slot, int (*test)(unsigned short *, int *),
        int *context);
extern int func_ov002_021b9cc4(unsigned short *a, int *b);
int Ov002_GetLowestSteelScorpionValue(int arg0, int arg1) {
    int buf = 0x10000;
    Ov002_FindSlotNodeWhere(arg0, arg1, func_ov002_021b9cc4, &buf);
    return (unsigned short)buf;
}
