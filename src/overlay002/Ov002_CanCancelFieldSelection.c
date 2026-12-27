extern int Ov002_GetActiveSelectionKind(void);

int Ov002_CanCancelFieldSelection(int allowForKindsTwoAndThree) {
    int selectionKind = Ov002_GetActiveSelectionKind();

    switch (selectionKind) {
    case 2:
    case 3:
        return allowForKindsTwoAndThree;
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
        return 1;
    case 0:
    case 1:
    case 9:
    case 10:
    default:
        return 0;
    }
}
