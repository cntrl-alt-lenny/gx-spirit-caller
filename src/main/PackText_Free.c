/* PackText_Free: three null-check Task_InvokeLocked + clear blocks on
 * gCardData.p1->{slot0@0, slot1@4, slot2@8}. Reloads the global each
 * use; last block uses predicated early-return (ldmeqia). */

extern void Task_InvokeLocked(void *p);

typedef struct Slots0202c3c8 {
    void *s0;            /* +0x0 */
    void *s4;            /* +0x4 */
    void *s8;            /* +0x8 */
} Slots0202c3c8;

typedef struct Ctx0202c3c8 {
    char            _pad_00[0x4];
    Slots0202c3c8  *p1;  /* +0x4 */
} Ctx0202c3c8;

extern Ctx0202c3c8 gCardData;

void PackText_Free(void) {
    if (gCardData.p1->s0 != 0) {
        Task_InvokeLocked(gCardData.p1->s0);
        gCardData.p1->s0 = 0;
    }
    if (gCardData.p1->s4 != 0) {
        Task_InvokeLocked(gCardData.p1->s4);
        gCardData.p1->s4 = 0;
    }
    if (gCardData.p1->s8 != 0) {
        Task_InvokeLocked(gCardData.p1->s8);
        gCardData.p1->s8 = 0;
    }
}
