#include "../game/ov002_duel.h"

typedef int (*Fn)(void);

extern Fn data_ov002_022ca898[];
extern int Ov002_SlotHasEffect(int, int, int);
extern int func_ov002_022662e4(void);

int func_ov002_021b07c8(void) {
    Fn fn;
    if (Ov002_SlotHasEffect(data_ov002_022cf08c.turnPlayer, 0xb, 0x151e) != 0) {
        if (func_ov002_022662e4() == 0) {
            return 0;
        }
    }
    fn = data_ov002_022ca898[data_ov002_022cf08c.turnStep];
    if (fn != 0) {
        if (fn() != 0) {
            data_ov002_022cf08c.stepState = 0;
            data_ov002_022cf08c.turnStep++;
        }
        return 0;
    }
    return 1;
}
