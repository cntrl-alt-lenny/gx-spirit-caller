/* MonsterPicture_FreeIndex: dispatch Task_InvokeLocked through 2-level indirection
 * and clear the slot.
 */

extern void Task_InvokeLocked(void *p);

typedef struct {
    char  _pad_00[0x8];
    void **slot;            /* +0x8: pointer to the actual handle slot */
} data_0219a93c_t;

extern data_0219a93c_t gCardData;

void MonsterPicture_FreeIndex(void) {
    void *p = *gCardData.slot;
    if (p == 0) return;
    Task_InvokeLocked(p);
    *gCardData.slot = 0;
}
