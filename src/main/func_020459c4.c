/* func_020459c4: return index of first zero halfword in arr (count of leading
 * nonzero entries). for-loop rotated by mwcc to: test arr[0], then
 * do{i++}while(arr[i]). i<<1 scales the halfword index; r2 holds i and result. */

int func_020459c4(unsigned short *arr) {
    int i;

    for (i = 0; arr[i] != 0; i++)
        ;
    return i;
}
