/* func_0202c374: three null-check Task_InvokeLocked + clear blocks on
 * data_0219a85c.p1->{slot0@0, slot1@4, slot2@8}. Reloads the global each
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

extern Ctx0202c3c8 data_0219a85c;

void func_0202c374(void) {
    if (data_0219a85c.p1->s0 != 0) {
        Task_InvokeLocked(data_0219a85c.p1->s0);
        data_0219a85c.p1->s0 = 0;
    }
    if (data_0219a85c.p1->s4 != 0) {
        Task_InvokeLocked(data_0219a85c.p1->s4);
        data_0219a85c.p1->s4 = 0;
    }
    if (data_0219a85c.p1->s8 != 0) {
        Task_InvokeLocked(data_0219a85c.p1->s8);
        data_0219a85c.p1->s8 = 0;
    }
}
