/* Ov002_CanActivateShiftingShadows: 021ff230 forwarding predicate — require the query,
 * then return 2 if Ov002_CountFittingSlots(self) reports >= 2. */

extern int func_ov002_021ff230(void *self, int);
extern int Ov002_CountFittingSlots(void *self);

int Ov002_CanActivateShiftingShadows(void *self, int arg1) {
    if (func_ov002_021ff230(self, arg1) == 0)
        return 0;
    if (Ov002_CountFittingSlots(self) >= 2)
        return 2;
    return 0;
}
