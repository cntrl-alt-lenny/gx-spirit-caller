/* func_020454a0: pair setter — write two args to two adjacent-ish globals.
 *
 * mwcc loads BOTH pool refs first, then stores — `&base[expr]` style would
 * fold to one pool. Two separate `&` globals is what produces this.
 */

extern int data_0219d9ec;
extern int data_0219d9e8;

void func_020454a0(int a, int b) {
    data_0219d9ec = a;
    data_0219d9e8 = b;
}
