#include "../game/ov004_core.h"
#include <runtime/string.h>

typedef struct {
    char pad[0xba4];
    int value0, value1;
} State;
extern unsigned char data_02104b98[];
extern char data_02104b9a[][26];
extern State data_02103fcc;
extern void func_02094688(const void *src, void *dst, unsigned size);
extern int func_02007218(void);
void func_ov004_021d6298(int index, char *src) {
    Ov004Scene *base = &data_ov004_0220b2a0;
    func_02094688(src + 2, &data_ov004_0220b2a0.opponent, 0x54);
    data_02104b98[index] = data_ov004_0220b2a0.opponent.nameLanguage;
    data_02103fcc.value1 = data_ov004_0220b2a0.opponent.looks;
    data_02103fcc.value0 = base->screen == 1 ? base->opponent.wifiLevel : base->opponent.level;
    strcpy(data_02104b9a[index], base->opponent.name);
    base->opponent.lastMet = func_02007218();
}
