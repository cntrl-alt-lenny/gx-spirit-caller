/* Card_IsRitualMonster: returns `Card_GetFrame() == 2`. */

extern int Card_GetFrame(int);
int Card_IsRitualMonster(int arg0) {
    return Card_GetFrame(arg0) == 2;
}
