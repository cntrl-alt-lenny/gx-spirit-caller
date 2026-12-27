/* func_02087d54: sub-shape 4 sibling — same recipe, different helper. */
extern void func_02095108(unsigned char tracks, int, int value);

void func_02087d54(unsigned char **pp, int arg1, int arg2) {
    unsigned char *p = *pp;
    if (p == 0) return;
    func_02095108(p[60], arg1, arg2);
}
