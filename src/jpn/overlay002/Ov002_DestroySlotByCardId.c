/* Ov002_DestroySlotByCardId: test bit (arg1 + arg0*16) in the mask returned by
 * func_ov002_021de32c(arg0^arg2, arg3, bit). */
extern int func_ov002_021de32c(int a, int b, int c);
int Ov002_DestroySlotByCardId(int arg0, int arg1, int arg2, int arg3) {
    int bit = 1 << (arg1 + arg0 * 16);
    return (func_ov002_021de32c(arg0 ^ arg2, arg3, bit) & bit) != 0;
}
