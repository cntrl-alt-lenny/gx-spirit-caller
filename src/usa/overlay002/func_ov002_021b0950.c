#include "../game/ov002_duel.h"

struct State {
    int unused;
    int side;
    char pad[0x21c];
    int mode;
    int value;
};
typedef int (*Fn)(void);

extern struct State data_ov002_022cd65c;

extern Fn data_ov002_022ca888[];
extern int func_ov002_021b150c(void);
extern int Ov002_RunCommandQueue(void);

int func_ov002_021b0950(void) {
    if (data_ov002_022ca888[data_ov002_022cf08c.duelStep] != 0) {
        if (data_ov002_022cf08c.linked != 0) {
            if (func_ov002_021b150c() == 0) return 1;
        }
        if (Ov002_RunCommandQueue() == 0) {
            if (data_ov002_022ca888[data_ov002_022cf08c.duelStep]() != 0) {
                data_ov002_022cf08c.duelStep++;
                data_ov002_022cf08c.stepState = 0;
            }
        }
        return 0;
    }
    data_ov002_022cd65c.mode = data_ov002_022cf08c.winner;
    if (data_ov002_022cf08c.winner == 2) {
        data_ov002_022cd65c.value = data_ov002_022cf08c.players[(data_ov002_022cd65c.side ^ 1) & 1].result;
    } else {
        data_ov002_022cd65c.value = data_ov002_022cf08c.players[data_ov002_022cd65c.side & 1].result;
    }
    return 1;
}
