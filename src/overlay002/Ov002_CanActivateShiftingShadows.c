/* Return 2 if the once-per-turn check passes and at least two slots fit. */

extern int Ov002_CanActivateOncePerTurn(void *effect, int);
extern int Ov002_CountFittingSlots(void *effect);

int Ov002_CanActivateShiftingShadows(void *self, int arg1) {
    if (Ov002_CanActivateOncePerTurn(self, arg1) == 0)
        return 0;
    if (Ov002_CountFittingSlots(self) >= 2)
        return 2;
    return 0;
}
