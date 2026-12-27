/* InsertMBlock: doubly-linked insert-after `a2` (or at head of `a0`); patch
 * neighbour f8/f12 links; return n. */
int *InsertMBlock(int *head, int *block, int *previous) {
    int *r3;

    block[2] = (int)previous;
    if (previous) {
        r3 = (int *)previous[3];
        previous[3] = (int)block;
    } else {
        r3 = (int *)head[0];
        head[0] = (int)block;
    }
    block[3] = (int)r3;
    if (r3) {
        r3[2] = (int)block;
    } else {
        head[1] = (int)block;
    }
    return block;
}
