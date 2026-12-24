/* Card_IsNormalMonster: returns `Card_GetKind() == 0`. */

extern int Card_GetKind(int);
int Card_IsNormalMonster(int arg0) {
    return Card_GetKind(arg0) == 0;
}
