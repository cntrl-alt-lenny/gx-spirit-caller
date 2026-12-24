/* func_ov002_021c023c: true iff Ov002_PassesDirectAttackRestrictions(arg0) holds and the
 * opposite player's Ov002_HasDirectAttackBlocker is clear. */
extern int Ov002_PassesDirectAttackRestrictions(int a, int);
extern int Ov002_HasDirectAttackBlocker(int a);
int func_ov002_021c023c(int arg0, int arg1) {
    if (Ov002_PassesDirectAttackRestrictions(arg0, arg1) == 0)
        return 0;
    return Ov002_HasDirectAttackBlocker(1 - arg0) == 0;
}
