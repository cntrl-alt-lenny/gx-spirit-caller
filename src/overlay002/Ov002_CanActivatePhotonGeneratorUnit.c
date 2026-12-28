/* Ov002_CanActivatePhotonGeneratorUnit: guard + threshold check. arg1 is forwarded straight
 * through to Ov002_CanActivateSummonFromDeckOrList (invisible from this function's own body).
 * Previously catalogued as a predicate-vs-branch wall. */

struct Ov002Effect;
extern int Ov002_CanActivateSummonFromDeckOrList(struct Ov002Effect *effect, struct Ov002Effect *previous);
extern int Ov002_CountFittingSlots(struct Ov002Effect *effect);

int Ov002_CanActivatePhotonGeneratorUnit(struct Ov002Effect *self, struct Ov002Effect *arg1) {
    if (Ov002_CanActivateSummonFromDeckOrList(self, arg1)) {
        return Ov002_CountFittingSlots(self) >= 2;
    }
    return 0;
}
