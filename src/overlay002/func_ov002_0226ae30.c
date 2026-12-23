/* func_ov002_0226ae30: func_ov002_0226ae50 with the kind 7 if `d` is set, else 1 if `c` is set,
 * else 0. */
extern void func_ov002_0226ae50(int player, int b, int kind);

void func_ov002_0226ae30(int player, int b, int c, int d) {
    int kind = 0;

    if (c != 0) kind = 1;
    if (d != 0) kind = 7;
    func_ov002_0226ae50(player, b, kind);
}
