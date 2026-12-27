extern int Ov002_CanActivateWithDiscardCost(void *effect, int);
int Ov002_CanActivateTribeInfectingVirus(void *arg0, int arg1) {
    return Ov002_CanActivateWithDiscardCost(arg0, arg1) ? 2 : 0;
}
