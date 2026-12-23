/* func_ov002_0226e98c: when 021bc538(arg0) and 021c37e4(arg0,arg1) >= 5,
 * report 021bb8d4(arg0, 0x1AA3) positive. */
extern int func_ov002_021bc538(int player);
extern int func_ov002_021c37e4(int player, int arg1);
extern int func_ov002_021bb8d4(int player, int code);

int func_ov002_0226e98c(int arg0, int arg1) {
    if (func_ov002_021bc538(arg0) != 0 && func_ov002_021c37e4(arg0, arg1) >= 5)
        return func_ov002_021bb8d4(arg0, 0x1AA3) > 0;
    return 0;
}
