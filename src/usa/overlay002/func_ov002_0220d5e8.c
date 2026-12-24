/* func_ov002_0220d5e8: require the 021ed3d0 query, then report the 021eb874
 * query (both run through Ov002_CountSlotsWhere). */
extern int Ov002_CountSlotsWhere(void *self, int (*fn)());
extern int func_ov002_021ed3d0(void *self, int player, int idx);
extern int func_ov002_021eb874(void *card, int side, int slot);

int func_ov002_0220d5e8(void *self) {
    if (Ov002_CountSlotsWhere(self, func_ov002_021ed3d0) == 0)
        return 0;
    return Ov002_CountSlotsWhere(self, func_ov002_021eb874) != 0;
}
