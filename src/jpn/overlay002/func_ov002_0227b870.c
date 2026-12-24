/* func_ov002_0227b870: try func_ov002_0227b8c8 first; on -1 ("not
 * found"), classify arg1 via Card_GetAttack/Card_GetDefence and retry
 * through func_ov002_0227b084, falling back to arg3 if that also
 * misses. */
extern int func_ov002_0227b8c8(int a, int b, int c, int d);
extern int Card_GetAttack(int id);
extern int Card_GetDefence(int id);
extern int func_ov002_0227b084(int a, int x, int y);

int func_ov002_0227b870(int arg0, int arg1, int arg2, int arg3) {
    int r = func_ov002_0227b8c8(arg0, arg1, arg2, 0);
    if (r != -1) return r;

    {
        int c1 = Card_GetAttack(arg1);
        int c2 = Card_GetDefence(arg1);
        r = func_ov002_0227b084(arg0, c1, c2);
        if (r != -1) return r;
        return arg3;
    }
}
