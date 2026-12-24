/* Card_IsUnion: returns `Card_GetKind() == 8`. */

extern int Card_GetKind(int);
int Card_IsUnion(int arg0) {
    return Card_GetKind(arg0) == 8;
}
