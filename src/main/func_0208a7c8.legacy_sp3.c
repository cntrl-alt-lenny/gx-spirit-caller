/* func_0208a7c8: begin/end-bracketed update step. Brackets the whole
 * function with OS_LockMutex(&data_021a5d18) / OS_UnlockMutex(&data_021a5d18)
 * (and, if data_021a5840 is set, the same pair on
 * data_021a5840+0x4c8), and in between: tests bit1 of a->field_110
 * (calls NNS_SndStrmStop(a) if set), tests bit0 (calls a->field_16c(a)
 * if set, a callback), then unconditionally calls func_0208a764(a).
 *
 * sp3 routing: consistent with the rest of this address range.
 */

#include <nitro/os_sync.h>

typedef struct {
    int bit0 : 1;
    int bit1 : 1;
} Field110_t;

typedef struct {
    char pad_00[0x110];
    Field110_t field_110;
    char pad_114[0x16c - 0x110 - 4];
    int (*field_16c)(void *a);
} Obj_0208a7c8_t;

extern void *data_021a5840;
extern void NNS_SndStrmStop(Obj_0208a7c8_t *a);
extern void func_0208a764(Obj_0208a7c8_t *a);

extern char data_021a5d18[];

void func_0208a7c8(Obj_0208a7c8_t *a) {
    OS_LockMutex(data_021a5d18);
    if (data_021a5840 != 0) {
        OS_LockMutex((char *) data_021a5840 + 0x4c8);
    }

    if (a->field_110.bit1) {
        NNS_SndStrmStop(a);
    }
    if (a->field_110.bit0) {
        a->field_16c(a);
    }

    func_0208a764(a);

    OS_UnlockMutex(data_021a5d18);
    if (data_021a5840 != 0) {
        OS_UnlockMutex((char *) data_021a5840 + 0x4c8);
    }
}
