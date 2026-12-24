/* CardData_Free: 9 repeated null-check Task_InvokeLocked + clear blocks
 * on (*gCardData)->f_XX, offsets in source order:
 * 0x30,0x34,0x2c,0x38,0x08,0x04,0x0c,0x10,0x14. Last block uses the
 * predicated early-return (ldmeqia). Models gCardData as a pointer
 * (the +0 member), matching matched sibling GameText_Free. */

extern void Task_InvokeLocked(void *p);

typedef struct State0219a93c {
    char  _pad_00[0x04];
    void *f_04;          /* +0x04 */
    void *f_08;          /* +0x08 */
    char  _pad_0c[0x0c - 0x0c];
    void *f_0c;          /* +0x0c */
    void *f_10;          /* +0x10 */
    void *f_14;          /* +0x14 */
    char  _pad_18[0x2c - 0x18];
    void *f_2c;          /* +0x2c */
    void *f_30;          /* +0x30 */
    void *f_34;          /* +0x34 */
    void *f_38;          /* +0x38 */
} State0219a93c;

extern State0219a93c *gCardData;

void CardData_Free(void) {
    if (gCardData->f_30 != 0) { Task_InvokeLocked(gCardData->f_30); gCardData->f_30 = 0; }
    if (gCardData->f_34 != 0) { Task_InvokeLocked(gCardData->f_34); gCardData->f_34 = 0; }
    if (gCardData->f_2c != 0) { Task_InvokeLocked(gCardData->f_2c); gCardData->f_2c = 0; }
    if (gCardData->f_38 != 0) { Task_InvokeLocked(gCardData->f_38); gCardData->f_38 = 0; }
    if (gCardData->f_08 != 0) { Task_InvokeLocked(gCardData->f_08); gCardData->f_08 = 0; }
    if (gCardData->f_04 != 0) { Task_InvokeLocked(gCardData->f_04); gCardData->f_04 = 0; }
    if (gCardData->f_0c != 0) { Task_InvokeLocked(gCardData->f_0c); gCardData->f_0c = 0; }
    if (gCardData->f_10 != 0) { Task_InvokeLocked(gCardData->f_10); gCardData->f_10 = 0; }
    if (gCardData->f_14 != 0) { Task_InvokeLocked(gCardData->f_14); gCardData->f_14 = 0; }
}
