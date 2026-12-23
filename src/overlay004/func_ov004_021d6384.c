#include "game/ov004_core.h"

typedef struct {
    char pad[0xba4];
    int value0, value1;
} State;
extern unsigned char data_02104c78[];
extern char data_02104c7a[][26];
extern State data_021040ac;
extern void func_02094688(const void *src, void *dst, unsigned size);
extern char *func_020aadf8(char *dst, const char *src);
extern int func_02007218(void);
void func_ov004_021d6384(int index, char *src) {
    Ov004Scene *base = &data_ov004_0220b500;
    func_02094688(src + 2, &data_ov004_0220b500.opponent, 0x54);
    data_02104c78[index] = data_ov004_0220b500.opponent.id;
    data_021040ac.value1 = data_ov004_0220b500.opponent.value;
    data_021040ac.value0 = base->screen == 1 ? base->opponent.unk42 : base->opponent.unk40;
    func_020aadf8(data_02104c7a[index], base->opponent.name);
    base->opponent.time = func_02007218();
}
