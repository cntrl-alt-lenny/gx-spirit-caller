/* func_ov002_0220d6d8: require the 021ed4c0 query, then report the 021eb964
 * query (both run through Ov002_CountSlotsWhere). */
extern int Ov002_CountSlotsWhere(void *self, int (*fn)());
extern int func_ov002_021ed4c0(void *self, int player, int idx);
extern int func_ov002_021eb964(void *card, int side, int slot);

int func_ov002_0220d6d8(void *self) {
    if (Ov002_CountSlotsWhere(self, func_ov002_021ed4c0) == 0)
        return 0;
    return Ov002_CountSlotsWhere(self, func_ov002_021eb964) != 0;
}
