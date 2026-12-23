/* func_ov002_0220d5e8: require the 021ed3d0 query, then report the 021eb874
 * query (both run through 02257790). */
extern int func_ov002_02257790(void *self, int (*fn)());
extern int func_ov002_021ed3d0(void);
extern int func_ov002_021eb874(void);

int func_ov002_0220d5e8(void *self) {
    if (func_ov002_02257790(self, func_ov002_021ed3d0) == 0)
        return 0;
    return func_ov002_02257790(self, func_ov002_021eb874) != 0;
}
