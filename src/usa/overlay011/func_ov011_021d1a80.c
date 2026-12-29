/* Ov011_GoToGoal: pick a signed-byte value from one of two lookup
 * tables (or a helper) by idx range, stash idx into the 284 bitfield's
 * idxbyte slot, then dispatch on the 264 mode word: mode 0 runs the settle
 * pass and writes state 4; mode 1 compares the picked value against a 268
 * sub-field and writes state 7 (match, via Ov011_WalkToGoal) or state 3 (mismatch,
 * via Ov011_LeaveAreaForGoal), both also stashing the value's low nibble.
 *
 *     stmdb sp!, {r4, r5, r6, lr}
 *     mov   r6, r0
 *     cmp   r6, #0x7d
 *     ldr   r4, .L_LIT0          ; gOv011_Map
 *     blt   .L_2c
 *     ...
 *     ldmia sp!, {r4, r5, r6, pc}
 */

extern char gOv011_Map[];
extern signed char gOv011_GoalPoints[];
extern signed char gOv011_PlaceList[];

extern int Duelist_GetRecordedArea(int a0);
extern void Ov011_EndWalking(void);
extern void Ov011_GoToGoalArea(int v);
extern void Ov011_WalkToGoal(int idx);
extern void Ov011_LeaveAreaForGoal(void);

void Ov011_GoToGoal(int idx) {
    char *b = gOv011_Map;
    int v;
    int mode;

    if (idx >= 0x7d) {
        v = *(signed char *)(gOv011_GoalPoints + (idx - 0x7d) * 6);
        goto have_v;
    }
    if (idx >= 0x66) {
        v = *(signed char *)(gOv011_PlaceList + (idx - 0x66) * 2);
        goto have_v;
    }
    v = Duelist_GetRecordedArea(idx);
have_v:;

    *(int *)(b + 0x284) = (*(int *)(b + 0x284) & ~0xff000) | (((unsigned int)idx << 24) >> 12);

    mode = *(int *)(b + 0x264);
    switch (mode) {
    case 0:
        Ov011_EndWalking();
        Ov011_GoToGoalArea(v);
        *(int *)(b + 0x284) = (*(int *)(b + 0x284) & ~0xf00) | (((unsigned int)v << 28) >> 20);
        *(int *)(b + 0x284) = (*(int *)(b + 0x284) & ~0xff) | 4;
        break;
    case 1: {
        unsigned int f268 = *(unsigned int *)(b + 0x268);
        if (v == (int)((f268 << 23) >> 28)) {
            Ov011_WalkToGoal(idx);
            *(int *)(b + 0x284) = (*(int *)(b + 0x284) & ~0xff) | 7;
            *(int *)(b + 0x284) = (*(int *)(b + 0x284) & ~0xf00) | (((unsigned int)v << 28) >> 20);
        } else {
            Ov011_LeaveAreaForGoal();
            *(int *)(b + 0x284) = (*(int *)(b + 0x284) & ~0xff) | 3;
            *(int *)(b + 0x284) = (*(int *)(b + 0x284) & ~0xf00) | (((unsigned int)v << 28) >> 20);
        }
        break;
    }
    }
}
