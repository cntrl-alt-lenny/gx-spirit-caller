/* Card_IsToon: returns `Card_GetKind() == 6`. */

extern int Card_GetKind(int);
int Card_IsToon(int arg0) {
    return Card_GetKind(arg0) == 6;
}
