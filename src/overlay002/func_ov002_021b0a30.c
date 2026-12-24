#include "game/ov002_duel.h"

struct State {
    int unused;
    int side;
    char pad[0x21c];
    int mode;
    int value;
};
typedef int (*Fn)(void);

extern struct State data_ov002_022cd73c;

extern Fn data_ov002_022ca988[];
extern int func_ov002_021b15ec(void);
extern int Ov002_RunCommandQueue(void);

int func_ov002_021b0a30(void) {
    if (data_ov002_022ca988[data_ov002_022cf16c.duelStep] != 0) {
        if (data_ov002_022cf16c.linked != 0) {
            if (func_ov002_021b15ec() == 0) return 1;
        }
        if (Ov002_RunCommandQueue() == 0) {
            if (data_ov002_022ca988[data_ov002_022cf16c.duelStep]() != 0) {
                data_ov002_022cf16c.duelStep++;
                data_ov002_022cf16c.stepState = 0;
            }
        }
        return 0;
    }
    data_ov002_022cd73c.mode = data_ov002_022cf16c.winner;
    if (data_ov002_022cf16c.winner == 2) {
        data_ov002_022cd73c.value = data_ov002_022cf16c.players[(data_ov002_022cd73c.side ^ 1) & 1].result;
    } else {
        data_ov002_022cd73c.value = data_ov002_022cf16c.players[data_ov002_022cd73c.side & 1].result;
    }
    return 1;
}
