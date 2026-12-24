/* Card_IsToken: returns `Card_GetKind() == 9`. */

extern int Card_GetKind(int);
int Card_IsToken(int arg0) {
    return Card_GetKind(arg0) == 9;
}
