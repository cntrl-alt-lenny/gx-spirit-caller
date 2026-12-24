/* Ov002_CanActivatePhotonGeneratorUnit: guard + threshold check. arg1 is forwarded straight
 * through to func_ov002_02207b3c (invisible from this function's own body).
 * Previously catalogued as a predicate-vs-branch wall. */

extern int func_ov002_02207b3c(void *self, void *arg1);
extern int Ov002_CountFittingSlots(void *self);

int Ov002_CanActivatePhotonGeneratorUnit(void *self, void *arg1) {
    if (func_ov002_02207b3c(self, arg1)) {
        return Ov002_CountFittingSlots(self) >= 2;
    }
    return 0;
}
