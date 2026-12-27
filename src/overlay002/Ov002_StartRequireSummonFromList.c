extern int Ov002_CanActivateSpecialSummonFromList(void *effect, int);
int Ov002_StartRequireSummonFromList(void *arg0, int arg1) {
    if (Ov002_CanActivateSpecialSummonFromList(arg0, arg1) != 0) return 1;
    return -1;
}
