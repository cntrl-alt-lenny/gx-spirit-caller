/* Ov002_AiUsesTheDarkDoor: C-39b helper1(self) cond + helper2(1-bit0, 0, 1) gt-check.
 *
 *   if (helper1(self) != 0) {
 *       if (helper2(1 - bit0, 0, 1) > 0) return 1;
 *   }
 *   return 0;
 */

struct F02291e94_F2 { unsigned short bit0 : 1; unsigned short rest : 15; };
struct F02291e94_Self { unsigned short f0; struct F02291e94_F2 f2; };

extern int func_ov002_02291160(struct F02291e94_Self *self, int);
extern int Ov002_CountMonstersWithFilters(unsigned int notbit, int zero, int one);

int Ov002_AiUsesTheDarkDoor(struct F02291e94_Self *self, int arg1) {
    if (func_ov002_02291160(self, arg1) != 0) {
        if (Ov002_CountMonstersWithFilters(1 - self->f2.bit0, 0, 1) > 0) return 1;
    }
    return 0;
}
