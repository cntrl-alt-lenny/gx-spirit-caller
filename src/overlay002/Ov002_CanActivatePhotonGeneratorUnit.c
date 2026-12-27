/* Ov002_CanActivatePhotonGeneratorUnit: guard + threshold check. arg1 is forwarded straight
 * through to Ov002_CanActivateSummonFromDeckOrList (invisible from this function's own body).
 * Previously catalogued as a predicate-vs-branch wall. */

extern int Ov002_CanActivateSummonFromDeckOrList(void *effect, void *previous);
extern int Ov002_CountFittingSlots(void *effect);

int Ov002_CanActivatePhotonGeneratorUnit(void *self, void *arg1) {
    if (Ov002_CanActivateSummonFromDeckOrList(self, arg1)) {
        return Ov002_CountFittingSlots(self) >= 2;
    }
    return 0;
}
