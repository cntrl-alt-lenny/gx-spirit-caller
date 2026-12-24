/* CellAnimation_Alloc: index -> Task_PostLocked(index * 0x54, 4, 0) as a tail call
 * (leaf, no frame -> bx). 0x54 is materialized then multiplied (mul r1,r0,r1). */

extern int Task_PostLocked(int a0, int a1, int a2);

int CellAnimation_Alloc(int index) {
    return Task_PostLocked(index * 0x54, 4, 0);
}
