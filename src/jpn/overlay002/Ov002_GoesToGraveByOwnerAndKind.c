extern int Ov002_GetRemoveInsteadMask(void);

int Ov002_GoesToGraveByOwnerAndKind(int a, int b) {
    int flags = Ov002_GetRemoveInsteadMask();
    if (flags & 1) {
        return 0;
    }
    if ((flags & 2) && b != 0) {
        return 0;
    }
    if (flags & 4) {
        if (a == 0) {
            return 0;
        }
    }
    if (flags & 8) {
        if (a == 1) {
            return 0;
        }
    }
    return 1;
}
