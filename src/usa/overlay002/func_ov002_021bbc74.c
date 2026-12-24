/* func_ov002_021bbc74: count i in [0,10] where pred1(arg0,i,arg2)!=0 AND
 * pred2(arg0,i)==0. */

extern int Ov002_SlotMatchesCardId(int a, int b, int c);
extern int Ov002_IsSlotProhibited(int a, int b);

int func_ov002_021bbc74(int arg0, int arg2)
{
    int i;
    int count = 0;
    for (i = 0; i <= 10; i++) {
        if (Ov002_SlotMatchesCardId(arg0, i, arg2) != 0) {
            if (Ov002_IsSlotProhibited(arg0, i) == 0)
                count++;
        }
    }
    return count;
}
