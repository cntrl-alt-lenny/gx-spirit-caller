#include "../game/ov004_core.h"

extern int data_ov004_02291388;
extern void *func_02032638(void);
struct func_02033488_struct;
extern int func_02033438(struct func_02033488_struct *p);
extern char *func_ov004_021c9c80(int a, int b);
extern int func_ov004_021d86ac(void *p, char *value, int flags);
static inline unsigned int take_flag(void *rec) {
    char *p = rec;
    int result;
    if (*(int *)(p + 0x38) != 0) {
        *(int *)(p + 0x38) = 0;
        result = 1;
    } else result = 0;
    return result;
}
static inline unsigned int is_busy(void) {
    int result;
    if (data_ov004_02291388 != 0) result = 1; else result = 0;
    return result;
}

void func_ov004_021d48d4(void *rec) {
    char *p = rec;
    if (take_flag(rec) != 0) {
        func_ov004_021d86ac(&data_ov004_02291388, func_ov004_021c9c80(0, 0x15), 0x12);
    }
    if (is_busy() != 0) return;
    data_ov004_0220b2a0.unk3ccc = 1;
    func_02033438(func_02032638());
    *(int *)(p + 0x30) = 0x22;
    *(int *)(p + 0x38) = 1;
    *(int *)(p + 0x3c) = 0;
}
