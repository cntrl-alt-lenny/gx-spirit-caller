/* func_ov002_0226ad40: func_ov002_0226ad60 with the kind 7 if `d` is set, else 1 if `c` is set,
 * else 0. */
extern void func_ov002_0226ad60(int player, int b, int kind);

void func_ov002_0226ad40(int player, int b, int c, int d) {
    int kind = 0;

    if (c != 0) kind = 1;
    if (d != 0) kind = 7;
    func_ov002_0226ad60(player, b, kind);
}
