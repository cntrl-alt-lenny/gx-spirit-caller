/* Card_IsSpirit: returns `Card_GetKind() == 7`. */

extern int Card_GetKind(int);
int Card_IsSpirit(int arg0) {
    return Card_GetKind(arg0) == 7;
}
