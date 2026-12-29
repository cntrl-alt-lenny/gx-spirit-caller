/* Ov011_FinishWalkIfArrived: if the view is settled (Ov011_HasArrived is false)
 * return 1; otherwise run the three settle passes and return 0.
 *
 *     stmdb sp!, {r3, lr}
 *     bl    Ov011_HasArrived
 *     cmp   r0, #0x0
 *     moveq r0, #0x1
 *     ldmeqia sp!, {r3, pc}
 *     bl    Ov011_EndWalking
 *     bl    Ov011_SpendPathTime
 *     bl    Ov011_ClearPath
 *     mov   r0, #0x0
 *     ldmia sp!, {r3, pc}
 */

extern int Ov011_HasArrived(void);
extern void Ov011_EndWalking(void);
extern void Ov011_SpendPathTime(void);
extern void Ov011_ClearPath(void);

int Ov011_FinishWalkIfArrived(void) {
    if (Ov011_HasArrived() == 0) return 1;
    Ov011_EndWalking();
    Ov011_SpendPathTime();
    Ov011_ClearPath();
    return 0;
}
