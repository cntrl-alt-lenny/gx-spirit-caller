struct node;
extern unsigned short Ov002_GetTargetSlot(struct node *arg0, int idx);
extern int Ov002_IsZoneFreeIncludingBattle(int side, int idx);

int Ov002_FitsZoneBesideFirstTarget(void *arg0, int arg1, int arg2) {
    int packed = Ov002_GetTargetSlot(arg0, 0);
    int kind = (unsigned char)((unsigned short)packed >> 8);
    if (arg2 > 4) return 0;
    if (arg2 != kind - 1 && arg2 != kind + 1) goto ret0;
    if (Ov002_IsZoneFreeIncludingBattle(arg1, arg2) == 0) return 0;
    return 1;
ret0:
    return 0;
}
