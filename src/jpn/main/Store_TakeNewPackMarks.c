/* Store_TakeNewPackMarks: loop 1..26 calling Pack_TakeNewMark(i), accumulate OR.
 * Note: try i first then acc to swap register allocation.
 */

extern int Pack_TakeNewMark(int x);

int Store_TakeNewPackMarks(void) {
    int i;
    int acc;
    acc = 0;
    for (i = 0; i < 0x1a; i++) {
        acc |= Pack_TakeNewMark(i + 1);
    }
    return acc;
}
