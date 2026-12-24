extern int Card_GetKind(int);

int Card_IsEffectMonster(int arg0)
{
    switch (Card_GetKind(arg0)) {
    case 1:
    case 3:
    case 5:
    case 7:
    case 6:
    case 8:
    case 10:
    case 12:
    case 11:
        return 1;
    default:
        return 0;
    }
}
