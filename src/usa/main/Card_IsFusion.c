/* Card_IsFusion: returns `Card_GetFrame() == 3`. */

extern int Card_GetFrame(int);
int Card_IsFusion(int arg0) {
    return Card_GetFrame(arg0) == 3;
}
