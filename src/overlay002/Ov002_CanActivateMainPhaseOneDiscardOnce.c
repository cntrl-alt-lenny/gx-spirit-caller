/* In state 2 check both the once-per-turn limit and the discard cost. */

extern char data_ov002_022d016c[];
extern int Ov002_CanActivateOncePerTurn(void *effect, int);
extern int Ov002_CanActivateWithDiscardCost(void *effect, int arg1);

int Ov002_CanActivateMainPhaseOneDiscardOnce(void *self, int arg1) {
    if (*(int *)(data_ov002_022d016c + 0xCF8) != 2)
        return 0;
    if (Ov002_CanActivateOncePerTurn(self, arg1) == 0)
        return 0;
    return Ov002_CanActivateWithDiscardCost(self, arg1) != 0;
}
