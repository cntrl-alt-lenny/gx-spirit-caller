/* func_ov002_021ca310: func_ov002_021ca1e8(arg0, Card_GetType(arg1)) must
 * be nonzero, then return whether Ov002_IsSummonAttributeValueAllowed(arg0,
 * Card_GetAttribute(arg1)) is nonzero.
 */

extern unsigned int Card_GetType(int id);
extern unsigned int Card_GetAttribute(int id);
extern int func_ov002_021ca1e8(int a, int b);
extern int Ov002_IsSummonAttributeValueAllowed(int a, int b);

int func_ov002_021ca310(int arg0, int arg1) {
    unsigned int t;
    int a;
    unsigned int t2;
    int b;

    t = Card_GetType(arg1);
    a = func_ov002_021ca1e8(arg0, t);
    if (a == 0) return 0;
    t2 = Card_GetAttribute(arg1);
    b = Ov002_IsSummonAttributeValueAllowed(arg0, t2);
    return b != 0;
}
