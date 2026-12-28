/* Ov002_ResolveCallOfTheMummy: C-39b MMIO state == 0x80 → helper bit-check + tail.
 *
 *   if (data[0x5a8/4] == 0x80) {
 *       if (helper(bit0) != 0) return 0;
 *   }
 *   return helper2(self, arg1);
 */

struct F02224398_F2 { unsigned short bit0 : 1; unsigned short rest : 15; };
struct F02224398_Self { unsigned short f0; struct F02224398_F2 f2; };

extern int gOv002_Chain[];
extern int Ov002_CountMonsters(int player);
struct Ov002Effect;
extern int Ov002_ResolveSpecialSummonFromHand(struct F02224398_Self *effect, struct Ov002Effect *previous);

int Ov002_ResolveCallOfTheMummy(struct F02224398_Self *self, struct Ov002Effect *arg1) {
    if (gOv002_Chain[0x5a8 / 4] == 0x80) {
        if (Ov002_CountMonsters(self->f2.bit0) != 0) return 0;
    }
    return Ov002_ResolveSpecialSummonFromHand(self, arg1);
}
