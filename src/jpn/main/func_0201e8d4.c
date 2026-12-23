/* func_0201e8d4: 2-case lookup. x==1 → 4, x==2 → 9, else 0. mwcc emits
 * branchy form with 3 separate return blocks (no predication).
 */

int func_0201e8d4(int x) {
    switch (x) {
    case 1: return 4;
    case 2: return 9;
    }
    return 0;
}
